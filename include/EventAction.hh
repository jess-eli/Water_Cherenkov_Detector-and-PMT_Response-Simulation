#ifndef EventAction_h
#define EventAction_h 1

#include "G4UserEventAction.hh"
#include "globals.hh"
#include "PMTHit.hh" 

namespace PMT { class RunAction; }

namespace PMTHit
{

class EventAction : public G4UserEventAction
{
public:
  EventAction(PMT::RunAction* runAction);
  ~EventAction() override = default;

  void BeginOfEventAction(const G4Event* event) override;
  void EndOfEventAction(const G4Event* event) override;

private:
  PMT::RunAction* fRunAction;
  G4int fPMT1_HCID;
  G4int fPMT2_HCID;

  PMTHitsCollection* GetHitsCollection(G4int hcID, const G4Event* event) const;
  
  void PrintEventStatistics(const G4String& pmtName, G4int photonCount, G4double totalEnergy) const;
};

}

#endif