#ifndef PMPHYSICSLISTS_HH
#define PMPHYSICSLISTS_HH


#include "G4VModularPhysicsList.hh"
#include "G4EmStandardPhysics.hh"
#include "G4RadioactiveDecayPhysics.hh"
#include "G4DecayPhysics.hh"
#include "G4EmLivermorePhysics.hh"
#include "G4EmParameters.hh"

class PMPhysicsList : public G4VModularPhysicsList {
  public:
    PMPhysicsList();
    ~PMPhysicsList();



}; 

#endif

/*

🔹 Key points:

Inherits from G4VModularPhysicsList — the Geant4 base class for assembling physics processes.

This lets you “plug in” prebuilt modules such as:

Electromagnetic (EM) interactions,

Optical processes,

Decay, hadronic, etc.'''

*/
