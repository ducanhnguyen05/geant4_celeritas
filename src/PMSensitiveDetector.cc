#include "PMSensitiveDetector.hh"

PMSensitiveDetector::PMSensitiveDetector(G4String name) : G4VSensitiveDetector(name)
{
    fTotalEnergyDeposited = 0.;
}

PMSensitiveDetector::~PMSensitiveDetector()
{
}

void PMSensitiveDetector::Initialize(G4HCofThisEvent *)
{
    fTotalEnergyDeposited = 0.;
}

G4bool PMSensitiveDetector::ProcessHits(G4Step *aStep, G4TouchableHistory *)
{
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    G4Track* track = aStep->GetTrack();
    G4StepPoint* preStep = aStep->GetPreStepPoint();

    // Record gamma energy when a gamma ENTERS the detector
    if (track->GetDefinition()->GetParticleName() == "gamma" &&
        preStep->GetStepStatus() == fGeomBoundary)
    {
        G4double eGamma = preStep->GetKineticEnergy() / keV;
        analysisManager->FillH1(1, eGamma);  // GammaInAll

        if (track->GetParentID() > 0)
        {
            analysisManager->FillH1(2, eGamma);  // GammaInSecondary
        }
    }

    // Keep the old deposited-energy scoring
    G4double energyDeposited = aStep->GetTotalEnergyDeposit();

    if (energyDeposited > 0.)
    {
        fTotalEnergyDeposited += energyDeposited;
    }

    return true;
}
void PMSensitiveDetector::EndOfEvent(G4HCofThisEvent *)
{
    if (fTotalEnergyDeposited <= 0.)
    {
        return;
    }

    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();
    G4int eventID = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();

    analysisManager->FillH1(0, fTotalEnergyDeposited / keV);

    analysisManager->FillNtupleIColumn(0, 0, eventID);
    analysisManager->FillNtupleDColumn(0, 1, fTotalEnergyDeposited / keV);
    analysisManager->AddNtupleRow(0);
}