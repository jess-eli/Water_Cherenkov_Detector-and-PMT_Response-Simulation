#include "PrimaryGenerator.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"
#include "G4ThreeVector.hh"

#include <cmath>

PrimaryGenerator::PrimaryGenerator()
  : G4VUserPrimaryGeneratorAction(),
    fParticleGun(nullptr),
    fPrimaryEnergyGeV(0.0)
{
    fParticleGun = new G4ParticleGun(1);

    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* muon    = particleTable->FindParticle("mu-");
    fParticleGun->SetParticleDefinition(muon);

    G4double E_muon = 9.3759 * GeV; 
    fParticleGun->SetParticleEnergy(E_muon);

    fPrimaryEnergyGeV = E_muon / GeV;
}

PrimaryGenerator::~PrimaryGenerator()
{
    delete fParticleGun;
}

void PrimaryGenerator::GeneratePrimaries(G4Event* anEvent)
{

    G4double r     = 1.0 * m; 
    G4double theta = 45.0 * deg;
    G4double phi   = 0.0 * deg;

    G4double x = r * std::sin(theta) * std::cos(phi);
    G4double y = r * std::sin(theta) * std::sin(phi);
    G4double z = r * std::cos(theta);

    G4ThreeVector pos(x, y, z);
    fParticleGun->SetParticlePosition(pos);

    G4ThreeVector momDir = -pos;
    momDir = momDir.unit();
    fParticleGun->SetParticleMomentumDirection(momDir);

    fParticleGun->SetParticleTime(0.*ns);

    fParticleGun->GeneratePrimaryVertex(anEvent);
}

G4double PrimaryGenerator::GetPrimaryEnergyGeV() const
{
    return fPrimaryEnergyGeV;
}
