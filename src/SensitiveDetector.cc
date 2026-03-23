#include "SensitiveDetector.hh"
#include "G4HCofThisEvent.hh"
#include "G4SDManager.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"


namespace PMTHit
{
SensitiveDetector::SensitiveDetector(const G4String& name, const G4String& hitsCollectionName)
  : G4VSensitiveDetector(name)
{
  collectionName.insert(hitsCollectionName);
}

void SensitiveDetector::Initialize(G4HCofThisEvent* hce)
{
  fHitsCollection = new PMTHitsCollection(SensitiveDetectorName, collectionName[0]);

  auto hcID = G4SDManager::GetSDMpointer()->GetCollectionID(collectionName[0]);

  hce->AddHitsCollection(hcID, fHitsCollection);
}

G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
  if (step->GetPostStepPoint()->GetStepStatus() != fGeomBoundary) {
    return false;
  }

  auto particle = step->GetTrack()->GetParticleDefinition();
  if (particle->GetParticleName() != "opticalphoton") {
    return false;
  }

  G4double energy = step->GetPreStepPoint()->GetKineticEnergy();
  if (energy < 1.9 * eV || energy > 4.1 * eV) {
    return false;
  }

  G4ThreeVector momentum = step->GetPreStepPoint()->GetMomentum();

  G4double time = step->GetPreStepPoint()->GetGlobalTime();

  auto hit = new PMTHit();
  hit->SetHit(energy, momentum);
  hit->SetTime(time);
  fHitsCollection->insert(hit);

  auto volumeName = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetName();
  G4cout << "[PMT HIT] En volumen: " << volumeName
         << "   Energía: " << energy/eV << " eV" 
         << G4endl;

  return true;
}

void SensitiveDetector::EndOfEvent(G4HCofThisEvent*)
{
  if (verboseLevel > 1) {
    auto nofHits = fHitsCollection->entries();
    G4cout << G4endl << "--------> PMT Hits Collection: " << nofHits
           << " hits registered in this event." << G4endl;
    for (std::size_t i = 0; i < nofHits; ++i) {
      (*fHitsCollection)[i]->Print();
    }
  }
}

}
