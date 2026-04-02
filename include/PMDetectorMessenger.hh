#ifndef PMDETECTORMESSENGER_HH
#define PMDETECTORMESSENGER_HH

#include "G4UImessenger.hh"
#include "globals.hh"

class PMDetectorConstruction;
class G4UIdirectory;
class G4UIcmdWithAString;
class G4UIcmdWithoutParameter;
class G4UIcmdWithADoubleAndUnit;
class G4UIcommand;

class PMDetectorMessenger : public G4UImessenger {
public:
    PMDetectorMessenger(PMDetectorConstruction* det);
    ~PMDetectorMessenger() override;

    void SetNewValue(G4UIcommand* command, G4String newValue) override;

private:
    PMDetectorConstruction* fDetector;

    G4UIdirectory* fSampleDir;
    G4UIcmdWithAString* fSetMaterialCmd;
    G4UIcmdWithoutParameter* fClearElementsCmd;
    G4UIcommand* fSetElementFractionCmd;
    G4UIcmdWithADoubleAndUnit* fSetDensityCmd;
};

#endif