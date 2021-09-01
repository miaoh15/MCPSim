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
    //fHistoManager->ReleaseMem();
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

void MCPProcessManager::FillSEY(G4double ERSEY, G4double RDSEY, G4double TSSEY){
    fHistoManager->FillSEY(ERSEY, RDSEY, TSSEY);
}

MCPProcessManager* MCPProcessManager::GetProcessManager(){
    if(!fProcessManager){
        fProcessManager = new MCPProcessManager;
    }
    return fProcessManager;
}