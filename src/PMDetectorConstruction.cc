#include "PMDetectorConstruction.hh"
#include "G4SDManager.hh"
#include "PMSensitiveDetector.hh"
#include "G4RunManager.hh"

PMDetectorConstruction::PMDetectorConstruction()
  : logicSample(nullptr),
    logicDetector(nullptr),
    fSampleMaterialName("G4_Fe"),
    fSampleDensity(2.70 * g/cm3),
    fMessenger(nullptr)
{
    fMessenger = new PMDetectorMessenger(this);
}

PMDetectorConstruction::~PMDetectorConstruction()
{
    delete fMessenger;
}

void PMDetectorConstruction::SetSampleMaterial(const G4String& name)
{
    fSampleMaterialName = name;

    if (logicSample) {
        G4Material* mat = BuildSampleMaterial();
        if (mat) {
            logicSample->SetMaterial(mat);
            G4RunManager::GetRunManager()->PhysicsHasBeenModified();
        }
    }
}

void PMDetectorConstruction::SetSampleDensity(double density)
{
    fSampleDensity = density;
}

void PMDetectorConstruction::ClearElementFractions()
{
    fElementFractions.clear();
    fElementOrder.clear();
}

void PMDetectorConstruction::AddElementFraction(const std::string& symbol, double fraction)
{
    if (fElementFractions.find(symbol) == fElementFractions.end()) {
        fElementOrder.push_back(symbol);
    }

    fElementFractions[symbol] = fraction;

    G4cout << "Added element " << symbol << " = " << fraction << " %" << G4endl;
}

G4Material* PMDetectorConstruction::BuildSampleMaterial()
{
    G4NistManager* nist = G4NistManager::Instance();

    if (fElementFractions.empty()) {
        return nist->FindOrBuildMaterial(fSampleMaterialName);
    }

    double sum = 0.0;
    for (const auto& kv : fElementFractions) {
        sum += kv.second;
    }

    if (sum <= 0.0) {
        G4cerr << "Error: custom sample has zero total fraction. Falling back to "
               << fSampleMaterialName << G4endl;
        return nist->FindOrBuildMaterial(fSampleMaterialName);
    }

    static int materialIndex = 0;
    G4String matName = "MacroSample_" + std::to_string(materialIndex++);

    G4Material* customMat =
        new G4Material(matName, fSampleDensity, (G4int)fElementFractions.size());

    for (const auto& symbol : fElementOrder) {
        auto it = fElementFractions.find(symbol);
        if (it == fElementFractions.end()) continue;

        G4Element* el = nist->FindOrBuildElement(symbol);
        if (!el) {
            G4cerr << "Warning: element " << symbol << " not found, skipping." << G4endl;
            continue;
        }

        double normalizedFraction = it->second / sum;
        customMat->AddElement(el, normalizedFraction);
    }

    G4cout << "Built custom sample material: " << matName
           << " density = " << G4BestUnit(fSampleDensity, "Volumic Mass") << G4endl;

    return customMat;
}

G4VPhysicalVolume* PMDetectorConstruction::Construct()
{
    G4bool checkOverlaps = true;

    G4NistManager* nist = G4NistManager::Instance();

    G4Material* worldMat  = nist->FindOrBuildMaterial("G4_AIR");
    G4Material* sampleMat = BuildSampleMaterial();
    G4Material* detMat    = nist->FindOrBuildMaterial("G4_Si");

    G4double worldSize = 1 * m;

    G4Box* solidWorld = new G4Box("solidWorld",
                                  worldSize/2,
                                  worldSize/2,
                                  worldSize/2);

    G4LogicalVolume* logicWorld =
        new G4LogicalVolume(solidWorld, worldMat, "logicWorld");

    G4VPhysicalVolume* physWorld =
        new G4PVPlacement(0,
                          G4ThreeVector(0., 0., 0.),
                          logicWorld,
                          "physWorld",
                          0,
                          false,
                          0,
                          checkOverlaps);

    G4double sampleSize  = 3.0 * cm;
    G4double sampleThick = 1.0 * mm;

    G4Box* solidSample = new G4Box("solidSample",
                                   sampleSize/2,
                                   sampleSize/2,
                                   sampleThick/2);

    logicSample = new G4LogicalVolume(solidSample, sampleMat, "logicSample");

    new G4PVPlacement(0,
                      G4ThreeVector(0., 0., 0.),
                      logicSample,
                      "physSample",
                      logicWorld,
                      false,
                      0,
                      checkOverlaps);

    G4VisAttributes* sampleVis =
        new G4VisAttributes(G4Colour(0.0, 1.0, 0.0, 1.0));
    sampleVis->SetForceSolid(true);
    logicSample->SetVisAttributes(sampleVis);

    G4double detSide   = 1.5 * cm;
    G4double detHalfXY = detSide / 2.0;
    G4double detHalfZ  = 0.25 * mm;

    G4Box* solidDetector =
        new G4Box("solidDetector", detHalfXY, detHalfXY, detHalfZ);

    logicDetector =
        new G4LogicalVolume(solidDetector, detMat, "logicDetector");

    G4double distance     = 1.5 * cm;
    G4double takeoffAngle = 45.0 * deg;

    G4double xPos = -distance * std::sin(takeoffAngle);
    G4double zPos = -distance * std::cos(takeoffAngle);

    G4ThreeVector posDet(xPos, 0., zPos);

    G4ThreeVector target(0., 0., 0.);
    G4ThreeVector w = (target - posDet).unit();

    G4ThreeVector tmp(0., 1., 0.);
    if (std::fabs(w.dot(tmp)) > 0.999) {
        tmp = G4ThreeVector(1., 0., 0.);
    }

    G4ThreeVector u = tmp.cross(w).unit();
    G4ThreeVector v = w.cross(u);

    G4RotationMatrix rotm(u, v, w);
    G4RotationMatrix* rotDet = new G4RotationMatrix(rotm.inverse());

    new G4PVPlacement(rotDet,
                      posDet,
                      logicDetector,
                      "physDetector",
                      logicWorld,
                      false,
                      0,
                      checkOverlaps);

    G4VisAttributes* detVis =
        new G4VisAttributes(G4Colour(1.0, 1.0, 0.0, 1.0));
    detVis->SetForceSolid(true);
    logicDetector->SetVisAttributes(detVis);




    return physWorld;
}

void PMDetectorConstruction::ConstructSDandField()
{
    auto* sensDet = new PMSensitiveDetector("SensitiveDetector");
    G4SDManager::GetSDMpointer()->AddNewDetector(sensDet);
    logicDetector->SetSensitiveDetector(sensDet);
}