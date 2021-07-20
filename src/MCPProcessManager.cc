#include "MCPProcessManager.hh"
#include "MCPHistoManager.hh"

using namespace std;

MCPProcessManager* MCPProcessManager::fProcessManager = 0;

MCPProcessManager::MCPProcessManager(){
    fProcessManager = this;
    fHistoManager = MCPHistoManager::GetHistoManager();
}

void MCPProcessManager::BeginOfRunAction(){
    fHistoManager->OpenFile("output.root");
    fHistoManager->CreateTree("event");
    fHistoManager->SetBranch();
}

void MCPProcessManager::EndOfRunAction(){
    fHistoManager->Write();
    fHistoManager->Close();
}

void MCPProcessManager::BeginOfEventAction(){
    fHistoManager->ClearVector();
}

void MCPProcessManager::EndOfEventAction(){
    fHistoManager->Fill();
}

void MCPProcessManager::PreUserTrackingAction(const G4Track* track){
    fHistoManager->SetValuePre(track);
}

void MCPProcessManager::PostUserTrackingAction(const G4Track* track){
    fHistoManager->SetValuePost(track);
}

MCPProcessManager* MCPProcessManager::GetProcessManager(){
    if(!fProcessManager){
        fProcessManager = new MCPProcessManager;
    }
    return fProcessManager;
}