/* ====================================================================
* This program is free software: you can redistribute it and/or modify 
* it under the terms of the GNU General Public License as published by 
* the Free Software Foundation, either version 3 of the License, or 
* (at your option) any later version.
* 
* This program is distributed in the hope that it will be useful, 
* but WITHOUT ANY WARRANTY; without even the implied warranty of 
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the 
* GNU General Public License for more details.
* 
* You should have received a copy of the GNU General Public License 
* along with this program. If not, see <https://www.gnu.org/licenses/>.
* ======================================================================
* 
* Author: Huaxing Peng
* Email: penghuaxing@ihep.ac.cn
* Author: Han Miao
* Email: miaohan@ihep.ac.cn
*/ 
#include "MCPProcessManager.hh"
#include "MCPHistoManager.hh"
#include "MCPSecEleYield.hh"
#include "MCPRandomSvc.hh"

#include "G4Run.hh"
#include "G4StateManager.hh"
#include "G4RunManager.hh"

using namespace std;

MCPProcessManager* MCPProcessManager::fProcessManager = 0;

MCPProcessManager::MCPProcessManager(){
    fProcessManager = this;
    parameters = MCPParameters::GetParameters();
    fHistoManager = MCPHistoManager::GetHistoManager();
    ProMessenger = new MCPProcessMessenger(this);
    random = MCPRandomSvc::GetRandomSvc();
    root_file_name = "output.root";
    event_random = 0;
    eventid = -1;
}

void MCPProcessManager::BeginOfRunAction(const G4Run* aRun){
    G4cout << "### Run " << aRun->GetRunID() << " start." << G4endl;
    if (parameters->MessengerVerbose)
    {
        G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
        G4cout << "root file name: " << root_file_name << G4endl;
        G4cout << "Root Seed Value: " << MCPRandomSvc::GetRandomROOT()->GetSeed() << G4endl;
        G4cout << "G4 Seed Value: " << G4Random::getTheSeed() << G4endl;
        auto state = G4StateManager::GetStateManager();
        G4cout << "state: " << state->GetCurrentState() << G4endl;
        G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
        parameters->PrintTableFormat();
    }
    // 设置这个run的随机数id为0到1000000000之间任意整数
    event_random = random->GetRandomROOT()->Integer(100000000);
    fHistoManager->OpenFile(root_file_name);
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
    fHistoManager->FillEventID(eventid, event_random);
    fHistoManager->Fill();
}

void MCPProcessManager::PreUserTrackingAction(const G4Track* track){
//    fHistoManager->SetValuePre(track);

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

    //fHistoManager->ClearVector();
}

void MCPProcessManager::PostUserTrackingAction(const G4Track* track){
//    fHistoManager->SetValuePost(track);
    eventid = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();
    //fHistoManager->FillEventID(eventid, event_random);
    //fHistoManager->Fill();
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

void MCPProcessManager::SetRootSeed(int seed = -1)
{
    if (seed < 0)
    {
        MCPRandomSvc::GetRandomSvc()->SetRandomSeedROOT(clock());
    }
    else
    {
        MCPRandomSvc::GetRandomSvc()->SetRandomSeedROOT(seed);
    }
}

void MCPProcessManager::SetG4Seed(int seed = -1)
{
    if (seed < 0)
    {
        MCPRandomSvc::GetRandomSvc()->SetRandomSeedG4(clock());
    }
    else
    {
        MCPRandomSvc::GetRandomSvc()->SetRandomSeedG4(seed);
    }
}

void MCPProcessManager::SetRootFileName(G4String file_name = "output.root")
{
    root_file_name = file_name;
}
