#include "MCPProcessManager.hh"
#include "MCPHistoManager.hh"
#include "MCPSecEleYield.hh"
#include "G4Run.hh"

using namespace std;

MCPProcessManager* MCPProcessManager::fProcessManager = 0;

MCPProcessManager::MCPProcessManager(){
    fProcessManager = this;
    parameters = MCPParameters::GetParameters();
    fHistoManager = MCPHistoManager::GetHistoManager();
}

void MCPProcessManager::BeginOfRunAction(const G4Run* aRun){
    G4cout << "### Run " << aRun->GetRunID() << " start." << G4endl;
    fHistoManager->OpenFile("output.root");
    fHistoManager->CreateTree("event");
    fHistoManager->SetBranch();
    G4Random::setTheSeed(clock());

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
	//debug print
	//=================================================
	G4cout << "penghuaxing PreTrack " << G4endl;
	//=================================================
    if(parameters->Verbose>=3) cout<<"*****************Track*********************"<<endl;

    if(track->GetTrackID()%100000 == 0) cout<<"The "<<track->GetTrackID()<<"th track."<<endl;

    //if (track->GetTrackID() == 1) return;

    if(track->GetCreatorProcess() != NULL) {
        if(parameters->Verbose>=3) cout<<"Process: "<<track->GetCreatorProcess()->GetProcessName()<<endl;
    }
    if(parameters->Verbose>=3){
        cout<<"TrackID: "<<track->GetTrackID()<<endl;
        cout<<"Energy: "<<track->GetKineticEnergy()/CLHEP::eV<<endl;
    }
}

void MCPProcessManager::PostUserTrackingAction(const G4Track* track){
    fHistoManager->SetValuePost(track);
	//debug print 
	//================================================
	G4cout << "penghuaxing PostTrack " << G4endl;
	//================================================
}

void MCPProcessManager::FillSEY(G4double ERSEY, G4double RDSEY, G4double TSSEY){
    fHistoManager->FillSEY(ERSEY, RDSEY, TSSEY);
}

void MCPProcessManager::UserSteppingAction(const G4Step* step){
    /*const MCPDetectorConstruction* detectorConstruction
      = static_cast<const MCPDetectorConstruction*>
        (G4RunManager::GetRunManager()->GetUserDetectorConstruction());*/

  G4Track* track = step->GetTrack();

  if(parameters->Verbose>=4){
    cout<<"Step Length: "<<step->GetStepLength()<<endl;
    //cout<<"Energy deposited: "<<step->GetTotalEnergyDeposit()/CLHEP::eV<<endl;
    cout<<"Step Energy: "<<track->GetKineticEnergy()/CLHEP::eV<<endl;
  }
}

MCPProcessManager* MCPProcessManager::GetProcessManager(){
    if(!fProcessManager){
        fProcessManager = new MCPProcessManager;
    }
    return fProcessManager;
}
