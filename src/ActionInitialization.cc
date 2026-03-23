#include "ActionInitialization.hh"

#include "RunAction.hh"
#include "EventAction.hh"

#include "SteppingAction.hh"


ActionInitialization::ActionInitialization(DetectorConstruction *detector)
: fDetConstruction(detector)
{}

ActionInitialization::~ActionInitialization()
{}

void ActionInitialization::BuildForMaster() const
{
    auto dummyGen = new PrimaryGenerator();
    SetUserAction(new PMT::RunAction(dummyGen));
}


#include "RunAction.hh"
#include "EventAction.hh"

void ActionInitialization::Build() const
{
    auto generator = new PrimaryGenerator();
    SetUserAction(generator);
    G4cout << "Se inició el generador" << G4endl;

    auto runAction = new PMT::RunAction(generator);
    SetUserAction(runAction);

    auto eventAction = new PMTHit::EventAction(runAction);
    SetUserAction(eventAction);

    SetUserAction(new SteppingAction());
}
