#include "MCPHistoManager.hh"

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
  z.clear();
}

void MCPHistoManager::SetBranch(){
    fHistoManager->SetBranch("TrackID", TrackID);
    fHistoManager->SetBranch("ParentID", ParentID);
    fHistoManager->SetBranch("CreatorProcess", CreatorProcess);
    fHistoManager->SetBranch("Pdg", Pdg);
    fHistoManager->SetBranch("P", P);
    fHistoManager->SetBranch("Pos", Pos);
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
    fHistoManager->SetBranch("Z", z);
}

void MCPHistoManager::Write(){
  fTestRooFile->Write();
}

void MCPHistoManager::Close(){
  fTestRooFile->Close();
}

void MCPHistoManager::SetValuePre(const G4Track* track){

  if(track->GetTrackID() == 1) return;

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

  const G4ThreeVector position = track->GetVertexPosition();
  FV position3 = FV(position.getX(), position.getY(), position.getZ(), track->GetGlobalTime());
  Pos.push_back(position3);
}

void MCPHistoManager::SetValuePost(const G4Track* track){

  if(track->GetTrackID() == 1) return;

  const G4ThreeVector momentum = track->GetMomentum();

  const G4double kinEnergy = track->GetKineticEnergy()/eV;
  kEnergy_e.push_back(kinEnergy);
  G4double m = track->GetDefinition()->GetPDGMass()/eV;
  G4double E = m+kinEnergy;

  FV momentum4 = FV(momentum.getX()/eV, momentum.getY()/eV, momentum.getZ()/eV, E);
  P_e.push_back(momentum4);

  const G4ThreeVector position = track->GetVertexPosition();
  FV position3 = FV(position.getX(), position.getY(), position.getZ(), track->GetGlobalTime());
  Pos_e.push_back(position3);
}

void MCPHistoManager::FillSEY(G4double _ERSEY, G4double _RDSEY, G4double _TSSEY){
  ERSEY.push_back(_ERSEY);
  RDSEY.push_back(_RDSEY);
  TSSEY.push_back(_TSSEY);
}

void MCPHistoManager::FillAngle(G4double _angle){
  theta_out.push_back(_angle);
}

void MCPHistoManager::FillZ(G4double _z){
  z.push_back(_z);
}

MCPHistoManager* MCPHistoManager::GetHistoManager(){
  if(!fHistoManager){
    fHistoManager = new MCPHistoManager;
  }
  return fHistoManager;
}