#include "MCPProcessManager.hh"
#include "MCPHistoManager.hh"
#include "MCPSecEleYield.hh"
#include "MCPRandomSvc.hh"

#include "G4Run.hh"

using namespace std;

MCPProcessManager* MCPProcessManager::fProcessManager = 0;

MCPProcessManager::MCPProcessManager(){
    fProcessManager = this;
    parameters = MCPParameters::GetParameters();
    fHistoManager = MCPHistoManager::GetHistoManager();

    p_root = MyRoot::GetMyRootPointer();
}

void MCPProcessManager::BeginOfRunAction(const G4Run* aRun){
    G4cout << "### Run " << aRun->GetRunID() << " start." << G4endl;
    fHistoManager->OpenFile("output.root");
    fHistoManager->CreateTree("event");
    fHistoManager->SetBranch();
//    MCPRandomSvc::GetRandomSvc()->SetRandomSeedG4(clock());
    MCPRandomSvc::GetRandomSvc()->SetRandomSeedG4(2022);
    MCPRandomSvc::GetRandomSvc()->SetRandomSeedROOT(1234);

    p_root->Initialize();
}

void MCPProcessManager::EndOfRunAction(){
    fHistoManager->Write();
    fHistoManager->Close();

    p_root->WriteClose();
}

void MCPProcessManager::BeginOfEventAction(){
    //fHistoManager->ReleaseMem();
    fHistoManager->ClearVector();
}

void MCPProcessManager::EndOfEventAction(){
    //fHistoManager->Fill();
}

void MCPProcessManager::PreUserTrackingAction(const G4Track* track){
    //fHistoManager->SetValuePre(track);

    if(parameters->Verbose>=3) cout<<"*****************Track*********************"<<endl;

    if(track->GetTrackID()%10000 == 0) cout<<"===============================\nThe "<<track->GetTrackID()<<"th track.\n===============================\n"<<endl;

    //if (track->GetTrackID() == 1) return;

    if(track->GetCreatorProcess() != NULL) {
        if(parameters->Verbose>=3) cout<<"Process: "<<track->GetCreatorProcess()->GetProcessName()<<endl;
    }
    if(parameters->Verbose>=3){
        cout<<"TrackID: "<<track->GetTrackID()<<endl;
        cout<<"Energy: "<<track->GetKineticEnergy()/CLHEP::eV<<endl;
    }

    fHistoManager->ClearVector();
}

void MCPProcessManager::PostUserTrackingAction(const G4Track* track){
    //fHistoManager->SetValuePost(track);
    fHistoManager->Fill();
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

G4bool MCPProcessManager::ProcessHits(G4Step* step){
    fHistoManager->SetSDHit(step);
    return true;
}

MCPProcessManager* MCPProcessManager::GetProcessManager(){
    if(!fProcessManager){
        fProcessManager = new MCPProcessManager;
    }
    return fProcessManager;
}
