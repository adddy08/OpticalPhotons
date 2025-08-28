#include "generator.hh"
#include "G4ParticleGun.hh"
#include "G4Gamma.hh"
#include "G4SystemOfUnits.hh"
#include "G4Event.hh"
#include "Randomize.hh"

MyPrimaryGenerator::MyPrimaryGenerator()
{
    fParticleGun = new G4ParticleGun(1); 

    fParticleGun->SetParticleDefinition(G4Gamma::GammaDefinition());
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
    fParticleGun->SetParticleEnergy(500. * keV); 
}

MyPrimaryGenerator::~MyPrimaryGenerator()
{
    delete fParticleGun;
}

void MyPrimaryGenerator::GeneratePrimaries(G4Event* anEvent)
{
    
    G4double x = (G4UniformRand() - 0.5) * 30.0 * cm;
    G4double y = (G4UniformRand() - 0.5) * 30.0 * cm;
    G4double z = -1.0 * cm;

    fParticleGun->SetParticlePosition(G4ThreeVector(x, y, z));
    fParticleGun->GeneratePrimaryVertex(anEvent);

    G4cout << "[PrimaryGenerator] Shooting gamma from (" << x/cm << ", " << y/cm << ", " << z/cm << ") cm\n";
}

