#include "PMDetectorMessenger.hh"
#include "PMDetectorConstruction.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcommand.hh"
#include "G4UIparameter.hh"
#include <sstream>

PMDetectorMessenger::PMDetectorMessenger(PMDetectorConstruction* det)
  : fDetector(det)
{
    fSampleDir = new G4UIdirectory("/sample/");
    fSampleDir->SetGuidance("Sample material control");

    fSetMaterialCmd = new G4UIcmdWithAString("/sample/setMaterial", this);
    fSetMaterialCmd->SetGuidance("Set sample material by Geant4/NIST name");
    fSetMaterialCmd->SetParameterName("matName", false);

    fClearElementsCmd = new G4UIcmdWithoutParameter("/sample/clearElements", this);
    fClearElementsCmd->SetGuidance("Clear custom element list");

    fSetDensityCmd = new G4UIcmdWithADoubleAndUnit("/sample/setDensity", this);
    fSetDensityCmd->SetGuidance("Set density for custom sample");
    fSetDensityCmd->SetParameterName("density", false);
    fSetDensityCmd->SetUnitCategory("Volumic Mass");

    fSetElementFractionCmd = new G4UIcommand("/sample/setElementFraction", this);
    fSetElementFractionCmd->SetGuidance("Add element mass fraction in percent");

    auto* p1 = new G4UIparameter("symbol", 's', false);
    auto* p2 = new G4UIparameter("fraction", 'd', false);

    fSetElementFractionCmd->SetParameter(p1);
    fSetElementFractionCmd->SetParameter(p2);
}

PMDetectorMessenger::~PMDetectorMessenger()
{
    delete fSetMaterialCmd;
    delete fClearElementsCmd;
    delete fSetElementFractionCmd;
    delete fSetDensityCmd;
    delete fSampleDir;
}

void PMDetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    if (command == fSetMaterialCmd) {
        fDetector->SetSampleMaterial(newValue);
    }
    else if (command == fClearElementsCmd) {
        fDetector->ClearElementFractions();
    }
    else if (command == fSetDensityCmd) {
        fDetector->SetSampleDensity(fSetDensityCmd->GetNewDoubleValue(newValue));
    }
    else if (command == fSetElementFractionCmd) {
        std::istringstream iss(newValue);
        std::string symbol;
        double fraction;
        iss >> symbol >> fraction;
        fDetector->AddElementFraction(symbol, fraction);
    }
}