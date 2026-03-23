#include "SteppingAction.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4ParticleDefinition.hh"
#include "G4OpticalPhoton.hh"
#include "G4VProcess.hh"
#include "G4SystemOfUnits.hh"
#include "G4ios.hh"
#include "G4UnitsTable.hh"

SteppingAction::SteppingAction()
{}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    G4Track* track = step->GetTrack();
    G4ParticleDefinition* particle = track->GetDefinition();

    if (particle == G4OpticalPhoton::OpticalPhotonDefinition()) {

        auto vol = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
        G4String volName = vol ? vol->GetName() : "undefined";

        auto creatorProcess = track->GetCreatorProcess();
        if (creatorProcess) {
            G4String processName = creatorProcess->GetProcessName();
            if (processName == "Cerenkov") {
                G4double energy = track->GetKineticEnergy();
                G4ThreeVector position = track->GetPosition();
            }
        }
    }
}
