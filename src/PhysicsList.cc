#include "PhysicsList.hh"

#include "G4EmStandardPhysics.hh"
#include "G4OpticalPhysics.hh"

PhysicsList::PhysicsList()
{
    RegisterPhysics(new G4EmStandardPhysics());

    G4OpticalPhysics* opticalPhysics = new G4OpticalPhysics();

    opticalPhysics->SetVerboseLevel(1);
    RegisterPhysics(opticalPhysics);
}

PhysicsList::~PhysicsList()
{
}