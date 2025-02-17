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
#include "MCPHistoManager.hh"
#include "MCPParameters.hh"
#include "MCPSecondaryElectron.hh"
#include "MCPSecEleYield.hh"

#include "globals.hh"
#include "G4UnitsTable.hh"
#include "G4Track.hh"

#include <TFile.h>
#include <TTree.h>
#include <TVector3.h>
#include <CLHEP/Units/SystemOfUnits.h>

using namespace std;
using namespace CLHEP;

MCPHistoManager* MCPHistoManager::fHistoManager = 0;

MCPHistoManager::MCPHistoManager()
 {
   fHistoManager = this;

   fSecEleYield = new MCPSecEleYield();
   fSecondaryElectron = new MCPSecondaryElectron();

   parameters = MCPParameters::GetParameters();
 }

MCPHistoManager::~MCPHistoManager()
{
}

void MCPHistoManager::Fill(){
  fTestTree->Fill();
}

void MCPHistoManager::OpenFile(string name){
  fTestRooFile = new TFile(name.c_str(), "RECREATE");
}

void MCPHistoManager::CreateTree(string name){
  fTestTree = new TTree(name.c_str(),"release");
}

void MCPHistoManager::ClearVector(){
  TrackID.clear();
  ParentID.clear();
  CreatorProcess.clear();
  Pdg.clear();
  P.clear();
  Pos.clear();
  detP.clear();
  detPos.clear();
  kEnergy.clear();
  kEnergy_e.clear();
  P_e.clear();
  Pos_e.clear();
  ERSEY.clear();
  RDSEY.clear();
  TSSEY.clear();
  theta_in.clear();
  theta_out.clear();
  P_Uz.clear();
  Pos_Uz.clear();
  P_e_Uz.clear();
  Pos_e_Uz.clear();
//  SecondaryStore.clear();
//  DPStore.clear();
}

void MCPHistoManager::SetBranch(){
    fHistoManager->SetBranch("EventID", eventID);
    fHistoManager->SetBranch("EidRandom", eventID_random);
    fHistoManager->SetBranch("TrackID", TrackID);
    fHistoManager->SetBranch("ParentID", ParentID);
    fHistoManager->SetBranch("CreatorProcess", CreatorProcess);
    fHistoManager->SetBranch("Pdg", Pdg);
    fHistoManager->SetBranch("P", P);
    fHistoManager->SetBranch("Pos", Pos);
    fHistoManager->SetBranch("detP", detP);
    fHistoManager->SetBranch("detPos", detPos);
    fHistoManager->SetBranch("kEnergy", kEnergy);
    fHistoManager->SetBranch("kEnergy_e", kEnergy_e);
    fHistoManager->SetBranch("P_e", P_e);
    fHistoManager->SetBranch("Pos_e", Pos_e);
    fHistoManager->SetBranch("ERSEY", ERSEY);
    fHistoManager->SetBranch("RDSEY", RDSEY);
    fHistoManager->SetBranch("TSSEY", TSSEY);
    fHistoManager->SetBranch("Theta_in", theta_in);
    fHistoManager->SetBranch("Theta_out", theta_out);
    fHistoManager->SetBranch("P_Uz", P_Uz);
    fHistoManager->SetBranch("Pos_Uz", Pos_Uz);
    fHistoManager->SetBranch("P_e_Uz", P_e_Uz);
    fHistoManager->SetBranch("Pos_e_Uz", Pos_e_Uz);
}

void MCPHistoManager::Write(){
  fTestRooFile->Write();
}

void MCPHistoManager::Close(){
  fTestRooFile->Close();
}

void MCPHistoManager::SetValuePre(const G4Track* track){

  //if(track->GetTrackID() == 1) return;

  TrackID.push_back(track->GetTrackID());
  ParentID.push_back(track->GetParentID());

  if(track->GetTrackID()!=1) CreatorProcess.push_back(track->GetCreatorProcess()->GetProcessName());
  else CreatorProcess.push_back("incident");

  Pdg.push_back(track->GetParticleDefinition()->GetPDGEncoding());

  const G4ThreeVector momentumD = track->GetVertexMomentumDirection();
  G4double m = track->GetDefinition()->GetPDGMass()/eV;
  const G4double kinEnergy = track->GetVertexKineticEnergy()/eV;
  kEnergy.push_back(kinEnergy);
  G4double E = kinEnergy+m;
  G4double R = sqrt(E*E-m*m)/momentumD.getR();
  G4ThreeVector momentum = G4ThreeVector(momentumD.getX()*R, momentumD.getY()*R, momentumD.getZ()*R);

  FV momentum4 = FV(momentum.getX(), momentum.getY(), momentum.getZ(), E);
  P.push_back(momentum4);

  G4ThreeVector momentum_Uz = momentum;
  momentum_Uz.rotateX(CLHEP::pi*parameters->m_hole_rotate/180);
  FV momentum4_Uz = FV(momentum_Uz.getX(), momentum_Uz.getY(), momentum_Uz.getZ(), E);
  P_Uz.push_back(momentum4_Uz);

  const G4ThreeVector position = track->GetVertexPosition();
  FV position3 = FV(position.getX(), position.getY(), position.getZ(), track->GetGlobalTime()/ns);
  Pos.push_back(position3);

  G4ThreeVector position_Uz = position;
  position_Uz.rotateX(CLHEP::pi*parameters->m_hole_rotate/180);
  FV position3_Uz = FV(position_Uz.getX(), position_Uz.getY(), position_Uz.getZ(), track->GetGlobalTime()/ns);
  Pos_Uz.push_back(position3_Uz);

  G4ThreeVector x0 = track->GetVertexPosition();
  fHistoManager->FillAngle(track->GetVertexMomentumDirection().angle(fSecondaryElectron->GetNormalDirection(x0)));
}

void MCPHistoManager::SetValuePost(const G4Track* track){

  //if(track->GetTrackID() == 1) return;

  const G4ThreeVector momentum = track->GetMomentum();

  const G4double kinEnergy = track->GetKineticEnergy()/eV;
  kEnergy_e.push_back(kinEnergy);
  G4double m = track->GetDefinition()->GetPDGMass()/eV;
  G4double E = m+kinEnergy;

  FV momentum4 = FV(momentum.getX()/eV, momentum.getY()/eV, momentum.getZ()/eV, E);
  P_e.push_back(momentum4);

  G4ThreeVector momentum_Uz = momentum;
  momentum_Uz.rotateX(CLHEP::pi*parameters->m_hole_rotate/180);
  FV momentum4_Uz = FV(momentum_Uz.getX()/eV, momentum_Uz.getY()/eV, momentum_Uz.getZ()/eV, E);
  P_e_Uz.push_back(momentum4_Uz);

  const G4ThreeVector position = track->GetPosition();
  FV position3 = FV(position.getX(), position.getY(), position.getZ(), track->GetGlobalTime()/ns);
  Pos_e.push_back(position3);

  G4ThreeVector position_Uz = position;
  position_Uz.rotateX(CLHEP::pi*parameters->m_hole_rotate/180);
  FV position3_Uz = FV(position_Uz.getX(), position_Uz.getY(), position_Uz.getZ(), track->GetGlobalTime()/ns);
  Pos_e_Uz.push_back(position3_Uz);

    G4ThreeVector x0 = track->GetPosition();
    FillAngleIn(track->GetMomentum().angle(fSecondaryElectron->GetNormalDirection(x0)));

    if(track->GetTrackID()!=1){
        G4double theta = momentum.angle(-fSecondaryElectron->GetNormalDirection(position));

        G4double energy = track->GetKineticEnergy();
        G4double coefficient = exp(-parameters->m_LoverLambda*(1-cos(theta)));
        G4double ERInitYield = coefficient*fSecEleYield->GetYieldER(energy);
        G4double RDInitYield = coefficient*fSecEleYield->GetYieldRD(energy);
        G4double TSInitYield = coefficient*fSecEleYield->GetYieldTS(energy);

        FillSEY(ERInitYield, RDInitYield, TSInitYield);
    }
}

void MCPHistoManager::SetSDHit(G4Step* step){

  G4bool Enter = step->IsFirstStepInVolume();

  G4Track* track = step->GetTrack();

  if(Enter){
    /*cout<<"TrackID: "<<track->GetTrackID()<<endl;
    cout<<"Momentum: "<<momentum<<endl;
    cout<<"Process: "<<track->GetCreatorProcess()->GetProcessName()<<endl;
    cout<<"Length: "<<track->GetTrackLength()<<endl;
    cout<<"Ek: "<<track->GetKineticEnergy()<<endl;*/
    const G4ThreeVector momentum = track->GetMomentum();
    G4double m = track->GetDefinition()->GetPDGMass()/eV;
    const G4double kinEnergy = track->GetKineticEnergy();
    G4double E = kinEnergy/eV+m;
    detP.push_back(FV(momentum.getX()/eV, momentum.getY()/eV, momentum.getZ()/eV, E));

    const G4ThreeVector position = track->GetPosition();

    detPos.push_back(FV(position.getX(), position.getY(), position.getZ(), track->GetGlobalTime()/ns));
    step->GetTrack()->SetTrackStatus(fStopAndKill);
  }
}

void MCPHistoManager::FillSEY(G4double _ERSEY, G4double _RDSEY, G4double _TSSEY){
  ERSEY.push_back(_ERSEY);
  RDSEY.push_back(_RDSEY);
  TSSEY.push_back(_TSSEY);
}

void MCPHistoManager::FillAngle(G4double _angle){
  theta_out.push_back(_angle);
}

void MCPHistoManager::FillAngleIn(G4double _angle){
  theta_in.push_back(_angle);
}

void MCPHistoManager::FillEventID(G4int id, G4int random_id)
{
  eventID = id;
  eventID_random = random_id;
}

/*void MCPHistoManager::FillSec(G4Track* track){
  SecondaryStore.push_back(track);
}

void MCPHistoManager::FillDP(G4DynamicParticle* DP){
  DPStore.push_back(DP);
}

void MCPHistoManager::ReleaseMem(){
  for(int i=0; i<SecondaryStore.size(); i++){
    delete SecondaryStore.at(i);
  }

  for(int i=0; i<DPStore.size(); i++){
    delete DPStore.at(i);
  }
}*/

MCPHistoManager* MCPHistoManager::GetHistoManager(){
  if(!fHistoManager){
    fHistoManager = new MCPHistoManager;
  }
  return fHistoManager;
}