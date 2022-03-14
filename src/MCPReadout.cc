#include "MCPReadout.hh"

MCPReadout::MCPReadout(G4String name)
    : G4VSensitiveDetector(name){
        fProcessManager = MCPProcessManager::GetProcessManager();
    }

MCPReadout::~MCPReadout(){
}

void MCPReadout::Initialize(G4HCofThisEvent* ){
}

G4bool MCPReadout::ProcessHits(G4Step* step, G4TouchableHistory*){
    return fProcessManager->ProcessHits(step);
}

void MCPReadout::EndOfEvent(G4HCofThisEvent* ){
}