#include "PMRunAction.hh"

using TMI = celeritas::TrackingManagerIntegration;

PMRunAction::PMRunAction()
{
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();
    analysisManager->SetNtupleMerging(true);

    analysisManager->CreateH1("Edep", "Energy deposit", 500, 0., 120);
    analysisManager->CreateH1("GammaInAll", "Gamma energy entering detector", 500, 0., 120.);
    analysisManager->CreateH1("GammaInSecondary", "Secondary gamma energy entering detector", 500, 0., 120.);

    analysisManager->CreateNtuple("Photons", "Photons");
    analysisManager->CreateNtupleIColumn("iEvent");
    analysisManager->CreateNtupleDColumn("fEnergy");
    analysisManager->FinishNtuple(0);
}

PMRunAction::~PMRunAction()
{
}

void PMRunAction::BeginOfRunAction(const G4Run* run)
{
    TMI::Instance().BeginOfRunAction(run);

    auto* analysisManager = G4AnalysisManager::Instance();

    if (analysisManager->GetFileName().empty())
        analysisManager->SetFileName("output");

    analysisManager->OpenFile();
}

void PMRunAction::EndOfRunAction(const G4Run *run)
{
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    analysisManager->Write();
    analysisManager->CloseFile();

    G4int runID = run->GetRunID();
    G4cout << "Finishing run " << runID << G4endl;

    TMI::Instance().EndOfRunAction(run);
}