#ifndef PMPRIMARYGENERATOR_HH
#define PMPRIMARYGENERATOR_HH

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "G4IonTable.hh"
#include "G4GeneralParticleSource.hh"

class PMPrimaryGenerator : public G4VUserPrimaryGeneratorAction{
  public:
    PMPrimaryGenerator();
    ~PMPrimaryGenerator();

    virtual void GeneratePrimaries(G4Event *);

  private:
    G4GeneralParticleSource* fParticleGun;;
};



#endif

/*
Inherits from G4VUserPrimaryGeneratorAction, which Geant4 calls at the start of each event to create initial particles.

Contains a pointer to G4ParticleGun, the simplest way to shoot particles into your geometry.
*/
