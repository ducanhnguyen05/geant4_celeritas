#include "PMPrimaryGenerator.hh"


PMPrimaryGenerator::PMPrimaryGenerator() {
    fParticleGun = new G4GeneralParticleSource();
}

PMPrimaryGenerator::~PMPrimaryGenerator() {
    delete fParticleGun;
}

void PMPrimaryGenerator::GeneratePrimaries(G4Event* anEvent) {
    fParticleGun->GeneratePrimaryVertex(anEvent);
}