#include <iostream>

#include "G4RunManager.hh"
#include "G4MTRunManager.hh"
#include "G4UImanager.hh"
#include "G4VisManager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include "PhysicsList.hh"
#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"
#include "SensitiveDetector.hh"

int main(int argc, char** argv)
{
    setenv("QT_QPA_PLATFORM", "xcb", 1);
    G4UIExecutive* ui = nullptr;
    if (argc == 1) {
        ui = new G4UIExecutive(argc, argv);
    }

#ifdef G4MULTITHREADED
    G4RunManager*  runManager = new G4RunManager;
#else
    G4RunManager* runManager = new G4RunManager;
#endif


    runManager->SetUserInitialization(new PhysicsList());
    auto detConstructor = new DetectorConstruction();
    runManager->SetUserInitialization(detConstructor);
    runManager->SetUserInitialization(new ActionInitialization(detConstructor));

    G4VisManager* visManager = new G4VisExecutive();
    visManager->Initialize();

    G4UImanager* UImanager = G4UImanager::GetUIpointer();

    if (ui) {
        UImanager->ApplyCommand("/control/execute vis.mac");
        ui->SessionStart();
        delete ui;
    } else {
        G4String command = "/control/execute ";
        G4String macroFile = argv[1];
        UImanager->ApplyCommand(command + macroFile);

    }

    delete visManager;
    delete runManager;

    return 0;
}
