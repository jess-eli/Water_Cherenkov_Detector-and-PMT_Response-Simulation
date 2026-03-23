#include "RunAction.hh"
#include <sstream>
#include <iomanip>

#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"
#include "globals.hh"
#include "G4Threading.hh"
#include "G4Run.hh"
#include "PrimaryGenerator.hh" 

#include <filesystem>
namespace fs = std::filesystem;

namespace PMT
{

RunAction::RunAction(PrimaryGenerator* gen)
  : G4UserRunAction(), fGen(gen)
{
  G4RunManager::GetRunManager()->SetPrintProgress(1);

  auto analysisManager = G4AnalysisManager::Instance();
  analysisManager->SetVerboseLevel(0);
  if (G4Threading::IsMultithreadedApplication()) {
    analysisManager->SetNtupleMerging(true);
  }
  
  analysisManager->CreateH1("PhotonE1", "Energia de fotones PMT #1", 100, 1.9*eV, 4.1*eV);
  analysisManager->CreateNtuple("Photons1", "Datos por fotón en el PMT #1");
  analysisManager->CreateNtupleIColumn("EventID");
  analysisManager->CreateNtupleIColumn("PhotonID");
  analysisManager->CreateNtupleDColumn("PhotonE");
  analysisManager->CreateNtupleDColumn("Time");
  analysisManager->CreateNtupleIColumn("PrimaryPDGID");
  analysisManager->CreateNtupleDColumn("PrimaryEnergy");
  analysisManager->FinishNtuple();

  analysisManager->CreateH1("PhotonE2", "Energia de fotones PMT #2", 100, 1.9*eV, 4.1*eV);
  analysisManager->CreateNtuple("Photons2", "Datos por fotón en el PMT #2");
  analysisManager->CreateNtupleIColumn("EventID");
  analysisManager->CreateNtupleIColumn("PhotonID");
  analysisManager->CreateNtupleDColumn("PhotonE");
  analysisManager->CreateNtupleDColumn("Time");
  analysisManager->CreateNtupleIColumn("PrimaryPDGID");
  analysisManager->CreateNtupleDColumn("PrimaryEnergy");
  analysisManager->FinishNtuple();
}

void RunAction::BeginOfRunAction(const G4Run* run)
{
  std::time_t t   = std::time(nullptr);
  std::tm      tm = *std::localtime(&t);

  char dateStr[16];
  std::strftime(dateStr, sizeof(dateStr), "%Y%m%d_%H%M", &tm);

  auto nev       = run->GetNumberOfEventToBeProcessed();
  G4double fBeamE_GeV = fGen ? fGen->GetPrimaryEnergyGeV() : 0.0;

  std::ostringstream s;
  s << "/home/elizabeth/Tanque-Cher_G4Water_muon-/root/"
    << dateStr << '-' << nev << '-' << std::fixed << std::setprecision(3)
    << fBeamE_GeV << "GeV";

  fs::path fRunDir = s.str();
  fs::create_directories(fRunDir);

  auto analysisManager = G4AnalysisManager::Instance();
  analysisManager->OpenFile((fRunDir / "run.root").string());

  G4cout << "Archivo de salida abierto: " << (fRunDir / "run.root")
         << " (" << analysisManager->GetType() << ")" << G4endl;
}

void RunAction::EndOfRunAction(const G4Run* )
{
  auto analysisManager = G4AnalysisManager::Instance();

  if (G4Threading::IsMasterThread()) {
    if (auto h1 = analysisManager->GetH1(0)) {
      G4cout << "\n ----> Estadísticas PMT #1:\n";
      G4cout << "  Entradas = " << h1->entries()
             << " Media = " << G4BestUnit(h1->mean(), "Energy")
             << "   RMS = " << G4BestUnit(h1->rms(), "Energy") << G4endl;
    }
    if (auto h2 = analysisManager->GetH1(1)) {
      G4cout << "\n ----> Estadísticas PMT #2:\n";
      G4cout << "  Entradas = " << h2->entries()
             << " Media = " << G4BestUnit(h2->mean(), "Energy")
             << "   RMS = " << G4BestUnit(h2->rms(), "Energy") << G4endl;
    }
  }

  analysisManager->Write();
  analysisManager->CloseFile();
}

RunAction::~RunAction()
{
}

}