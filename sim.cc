#include <iostream>

#include "G4RunManager.hh"
#include "G4MTRunManager.hh"
#include "G4UImanager.hh"
#include "G4VisManager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include "PMPhysicsList.hh"
#include "PMDetectorConstruction.hh"
#include "PMActionInitialization.hh"

// Celeritas
#include <CeleritasG4.hh>

using TMI = celeritas::TrackingManagerIntegration;

namespace
{
celeritas::SetupOptions MakeCelerOptions()
{
  celeritas::SetupOptions opts;

  // No magnetic field in this app
  opts.make_along_step = celeritas::UniformAlongStepFactory();

  // Save Celeritas diagnostics
  opts.output_file = "sim-celeritas.out.json";

  return opts;
}
}

int main(int argc, char** argv) {

#ifdef G4MULTITHREADED
  G4MTRunManager* runManager = new G4MTRunManager;
#else
  G4RunManager* runManager = new G4RunManager;
#endif

  // Detector
  runManager->SetUserInitialization(new PMDetectorConstruction());

  // Physics + Celeritas tracking offload
  auto& tmi = TMI::Instance();
  auto* physicsList = new PMPhysicsList();
  physicsList->RegisterPhysics(new celeritas::TrackingManagerConstructor(&tmi));
  runManager->SetUserInitialization(physicsList);

  // Actions
  runManager->SetUserInitialization(new PMActionInitialization());

  // Celeritas options must be set before initialize
  tmi.SetOptions(MakeCelerOptions());

  G4UImanager* UImanager = G4UImanager::GetUIpointer();

  if (argc >= 2) {
    G4String command = "/control/execute ";
    G4String fileName = argv[1];
    UImanager->ApplyCommand(command + fileName);
  }
  else {
    G4UIExecutive* ui = new G4UIExecutive(argc, argv);

    G4VisManager* visManager = new G4VisExecutive();
    visManager->Initialize();

    UImanager->ApplyCommand("/control/execute vis.mac");

    ui->SessionStart();

    delete visManager;
    delete ui;
  }

  delete runManager;
  return 0;
}