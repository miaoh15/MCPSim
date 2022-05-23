#include "ProcessMessenger.hh"
#include "MCPProcessManager.hh"
#include "G4StateManager.hh"

ProcessMessenger::ProcessMessenger(MCPProcessManager * pro)
    :G4UImessenger(),
    processmanager(pro)
{
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
    G4cout << "Process Messenger Initilize" << G4endl;
    auto state = G4StateManager::GetStateManager();
	G4cout << "state: " << state->GetCurrentState() << G4endl;
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
    prodir = new G4UIdirectory("/process/");
    prodir->SetGuidance("Process Setup");

    RootSeed = new G4UIcmdWithAnInteger("/process/rootseed", this);
    RootSeed->SetGuidance("Set Root Random Seed");
    RootSeed->SetParameterName("rootseed", true, false);
    RootSeed->SetDefaultValue(-1);
    RootSeed->AvailableForStates(G4State_PreInit);
    
    G4Seed = new G4UIcmdWithAnInteger("/process/g4seed", this);
    G4Seed->SetGuidance("Set G4Random:SetSeed() Method seed");
    G4Seed->SetParameterName("g4seed", true, false);
    G4Seed->SetDefaultValue(-1);
    G4Seed->AvailableForStates(G4State_PreInit);

    RootFileName = new G4UIcmdWithAString("/process/rootname", this);
    RootFileName->SetGuidance("Set Root File Name");
    RootFileName->SetParameterName("rootname", true, false);
    RootFileName->SetDefaultValue("output.root");
    G4Seed->AvailableForStates(G4State_PreInit);
}

ProcessMessenger::~ProcessMessenger()
{
    delete prodir;
    delete RootSeed;
    delete G4Seed;
    delete RootFileName;
}

void ProcessMessenger::SetNewValue(G4UIcommand * cmd, G4String newValue)
{
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
    G4cout << "Process Messenger SetNewValue" << G4endl;
    auto state = G4StateManager::GetStateManager();
	G4cout << "state: " << state->GetCurrentState() << G4endl;
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
    if (cmd == RootSeed)
    {
        processmanager->SetRootSeed(RootSeed->GetNewIntValue(newValue));
    }
    if (cmd == G4Seed)
    {
        processmanager->SetG4Seed(G4Seed->GetNewIntValue(newValue));
    }
    if (cmd == RootFileName)
    {
        processmanager->SetRootFileName(newValue);
    }

}