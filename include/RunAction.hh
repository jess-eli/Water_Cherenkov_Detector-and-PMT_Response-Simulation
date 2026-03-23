#ifndef RunAction_h
#define RunAction_h 

#include "G4UserRunAction.hh" 
#include <filesystem>
#include "PrimaryGenerator.hh" 
namespace fs = std::filesystem;


class G4Run;

namespace PMT
{
class RunAction : public G4UserRunAction 
{
  public:
    RunAction(PrimaryGenerator* gen);
    ~RunAction() override;

    void BeginOfRunAction(const G4Run*) override; 
    void EndOfRunAction(const G4Run*) override; 

    fs::path GetRunDir() const { return fRunDir; }

  private:
    PrimaryGenerator* fGen = nullptr; 
    double            fBeamE_GeV = 0.0; 
    fs::path          fRunDir;         
};

}  

#endif
