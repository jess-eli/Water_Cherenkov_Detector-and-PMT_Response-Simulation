#ifndef SensitiveDetector_h
#define SensitiveDetector_h 1

#include "PMTHit.hh"

#include "G4VSensitiveDetector.hh"
#include "globals.hh"

class G4Step;
class G4HCofThisEvent;
class G4TouchableHistory;

namespace PMTHit
{
class SensitiveDetector : public G4VSensitiveDetector
{
  public:
    SensitiveDetector(const G4String& name, const G4String& hitsCollectionName);
    ~SensitiveDetector() override = default;

    void Initialize(G4HCofThisEvent* hitCollection) override;
    G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;
    void EndOfEvent(G4HCofThisEvent* hitCollection) override;

  private:
    PMTHitsCollection* fHitsCollection = nullptr; 
};

}  

#endif
