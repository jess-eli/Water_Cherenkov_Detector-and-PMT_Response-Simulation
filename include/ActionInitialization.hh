#ifndef ACTIONINITIALIZATION_HH
#define ACTIONINITIALIZATION_HH

#include "G4VUserActionInitialization.hh"

#include "PrimaryGenerator.hh"
#include "SensitiveDetector.hh"
#include "DetectorConstruction.hh"

class ActionInitialization : public G4VUserActionInitialization
{
public:
    ActionInitialization(DetectorConstruction *);
    ~ActionInitialization();
    
    virtual void BuildForMaster() const;
    virtual void Build() const;
private:
    DetectorConstruction *fDetConstruction = nullptr;
};

#endif