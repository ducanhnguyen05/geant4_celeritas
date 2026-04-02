#ifndef PMDETECTORCONSTRUCTION_HH
#define PMDETECTORCONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4SDManager.hh"
#include "G4RunManager.hh"

#include "PMSensitiveDetector.hh"
#include "PMDetectorMessenger.hh"

#include <map>
#include <vector>
#include <string>

#include "G4SubtractionSolid.hh"


#include "G4SubtractionSolid.hh"
#include "G4Tubs.hh"
#include <cmath>

class PMDetectorConstruction : public G4VUserDetectorConstruction {
public:
    PMDetectorConstruction();
    ~PMDetectorConstruction() override;

    G4VPhysicalVolume* Construct() override;
    void ConstructSDandField() override;

    void SetSampleMaterial(const G4String& name);
    void ClearElementFractions();
    void AddElementFraction(const std::string& symbol, double fraction);
    void SetSampleDensity(double density);

private:
    G4Material* BuildSampleMaterial();

private:
    G4LogicalVolume* logicSample;
    G4LogicalVolume* logicDetector;

    G4String fSampleMaterialName;
    double fSampleDensity;

    std::map<std::string, double> fElementFractions;
    std::vector<std::string> fElementOrder;

    PMDetectorMessenger* fMessenger;
};

#endif