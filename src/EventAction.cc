#include "EventAction.hh"
#include "PMTHit.hh"
#include "RunAction.hh"

#include "G4AnalysisManager.hh"
#include "G4Event.hh"
#include "G4HCofThisEvent.hh"
#include "G4RunManager.hh"
#include "G4SDManager.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"
#include "G4PrimaryParticle.hh"
#include "G4PrimaryVertex.hh"

#include <iomanip>

namespace PMTHit
{

EventAction::EventAction(PMT::RunAction* runAction)
  : G4UserEventAction(),
    fRunAction(runAction),
    fPMT1_HCID(-1),
    fPMT2_HCID(-1)
{}

PMTHitsCollection* EventAction::GetHitsCollection(G4int hcID, const G4Event* event) const
{
  auto hitsCollection = static_cast<PMTHitsCollection*>(event->GetHCofThisEvent()->GetHC(hcID));
  if (!hitsCollection) {
    G4ExceptionDescription msg;
    msg << "Cannot access hits collection ID " << hcID;
    G4Exception("EventAction::GetHitsCollection()", "MyCode0003", FatalException, msg);
  }
  return hitsCollection;
}

void EventAction::PrintEventStatistics(const G4String& pmtName, G4int photonCount, G4double totalEnergy) const
{
  G4cout << "   " << pmtName << ": total photons: " << std::setw(7) << photonCount
         << "   total energy: " << std::setw(7) << G4BestUnit(totalEnergy, "Energy")
         << G4endl;
}

void EventAction::BeginOfEventAction(const G4Event*) {}

void EventAction::EndOfEventAction(const G4Event* event)
{
  auto analysisManager = G4AnalysisManager::Instance();
  G4int eventID = event->GetEventID();

  const G4PrimaryVertex* primaryVertex = event->GetPrimaryVertex();
  const G4PrimaryParticle* primaryParticle = primaryVertex->GetPrimary();
  G4int primaryPDGID = primaryParticle->GetPDGcode();
  G4double primaryEnergy = primaryParticle->GetKineticEnergy();

  if (fPMT1_HCID == -1) {
    fPMT1_HCID = G4SDManager::GetSDMpointer()->GetCollectionID("PMT1_HitsCollection");
    fPMT2_HCID = G4SDManager::GetSDMpointer()->GetCollectionID("PMT2_HitsCollection");
  }

  auto hitsCollection1 = GetHitsCollection(fPMT1_HCID, event);
  auto hitsCollection2 = GetHitsCollection(fPMT2_HCID, event);

  G4int photonCount1 = hitsCollection1->entries();
  G4int photonCount2 = hitsCollection2->entries();

  if (photonCount1 == 0 && photonCount2 == 0) return;

  G4double t_first_hit = DBL_MAX; 

  for (G4int i = 0; i < photonCount1; ++i) {
    G4double t = (*hitsCollection1)[i]->GetTime();
    if (t < t_first_hit) t_first_hit = t;
  }
  for (G4int i = 0; i < photonCount2; ++i) {
    G4double t = (*hitsCollection2)[i]->GetTime();
    if (t < t_first_hit) t_first_hit = t;
  }

  G4double totalEnergy1 = 0.;
  for (G4int i = 0; i < photonCount1; ++i) {
    auto hit = (*hitsCollection1)[i];
    G4double energy = hit->GetPhotonEnergy();
    totalEnergy1 += energy;

    analysisManager->FillH1(0, energy);
    
    analysisManager->FillNtupleIColumn(0, 0, eventID);
    analysisManager->FillNtupleIColumn(0, 1, i);
    analysisManager->FillNtupleDColumn(0, 2, energy);
    analysisManager->FillNtupleDColumn(0, 3, hit->GetTime() - t_first_hit);
    analysisManager->FillNtupleIColumn(0, 4, primaryPDGID);
    analysisManager->FillNtupleDColumn(0, 5, primaryEnergy / GeV);
    analysisManager->AddNtupleRow(0);
  }

  G4double totalEnergy2 = 0.;
  for (G4int i = 0; i < photonCount2; ++i) {
    auto hit = (*hitsCollection2)[i];
    G4double energy = hit->GetPhotonEnergy();
    totalEnergy2 += energy;

    analysisManager->FillH1(1, energy);
    
    analysisManager->FillNtupleIColumn(1, 0, eventID);
    analysisManager->FillNtupleIColumn(1, 1, i);
    analysisManager->FillNtupleDColumn(1, 2, energy);
    analysisManager->FillNtupleDColumn(1, 3, hit->GetTime() - t_first_hit);
    analysisManager->FillNtupleIColumn(1, 4, primaryPDGID);
    analysisManager->FillNtupleDColumn(1, 5, primaryEnergy / GeV);
    analysisManager->AddNtupleRow(1);
  }
 
  auto printModulo = G4RunManager::GetRunManager()->GetPrintProgress();
  if ((printModulo > 0) && (eventID % printModulo == 0)) {
    G4cout << "--> End of event: " << eventID << " (t0 = " << G4BestUnit(t_first_hit, "Time") << ")" << G4endl;
    PrintEventStatistics("PMT #1 (Superior)", photonCount1, totalEnergy1);
    PrintEventStatistics("PMT #2 (Inferior)", photonCount2, totalEnergy2);
  }
}

}