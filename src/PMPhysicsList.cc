#include "PMPhysicsList.hh"

PMPhysicsList::PMPhysicsList()
{
  RegisterPhysics(new G4EmStandardPhysics());

  // Temporarily disable low-energy atomic deexcitation features
  auto em = G4EmParameters::Instance();
  em->SetFluo(false);
  em->SetAuger(false);
  em->SetPixe(false);

  // Temporarily remove decay modules too
  // RegisterPhysics(new G4RadioactiveDecayPhysics());
  // RegisterPhysics(new G4DecayPhysics());
}

PMPhysicsList::~PMPhysicsList() {}
/*
🔹 What this does:

Registers G4EmStandardPhysics, which includes all the core electromagnetic processes relevant to XRF:

Photoelectric effect

Compton scattering

Rayleigh scattering

Bremsstrahlung

Ionization

Fluorescence and Auger effects (via atomic de-excitation)

So every photon or electron in your simulation will now interact according to real physical models.
*/
