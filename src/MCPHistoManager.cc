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

/*void MCPHistoManager::SetBranch(string name, vector<double>* pVecD){
  fTestTree->Branch(name.c_str(), pVecD);
}

void MCPHistoManager::SetBranch(string name, vector<int>* pVecI){
  fTestTree->Branch(name.c_str(), pVecI);
}

void MCPHistoManager::SetBranch(string name, vector<string>* pVecS){
  fTestTree->Branch(name.c_str(), pVecS);
}*/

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
  /*Px.clear();
  Py.clear();
  Pz.clear();
  Posx.clear();
  Posy.clear();
  Posz.clear();*/
  P.clear();
  Pos.clear();
  kEnergy.clear();
  kEnergy_e.clear();
  P_e.clear();
  Pos_e.clear();
  ERSEY.clear();
  RDSEY.clear();
  TSSEY.clear();
}

void MCPHistoManager::SetBranch(){
    fHistoManager->SetBranch("TrackID", TrackID);
    fHistoManager->SetBranch("ParentID", ParentID);
    fHistoManager->SetBranch("CreatorProcess", CreatorProcess);
    fHistoManager->SetBranch("Pdg", Pdg);
    /*fHistoManager->SetBranch("Px", &Px);
    fHistoManager->SetBranch("Py", &Py);
    fHistoManager->SetBranch("Pz", &Pz);
    fHistoManager->SetBranch("Posx", &Posx);
    fHistoManager->SetBranch("Posy", &Posy);
    fHistoManager->SetBranch("Posz", &Posz);
    fHistoManager->SetBranch("Px_p", &Px_p);*/
    fHistoManager->SetBranch("P", P);
    fHistoManager->SetBranch("Pos", Pos);
    fHistoManager->SetBranch("kEnergy", kEnergy);
    fHistoManager->SetBranch("kEnergy_e", kEnergy_e);
    fHistoManager->SetBranch("P_e", P_e);
    fHistoManager->SetBranch("Pos_e", Pos_e);
    fHistoManager->SetBranch("ERSEY", ERSEY);
    fHistoManager->SetBranch("RDSEY", RDSEY);
    fHistoManager->SetBranch("TSSEY", TSSEY);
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

  /*Px.push_back(momentum.getX());
  Py.push_back(momentum.getY());
  Pz.push_back(momentum.getZ());*/

  const G4ThreeVector position = track->GetVertexPosition();
  FV position3 = FV(position.getX(), position.getY(), position.getZ(), track->GetGlobalTime());
  Pos.push_back(position3);
  /*Posx.push_back(position.getX());
  Posy.push_back(position.getY());
  Posz.push_back(position.getZ());*/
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

MCPHistoManager* MCPHistoManager::GetHistoManager(){
  if(!fHistoManager){
    fHistoManager = new MCPHistoManager;
  }
  return fHistoManager;
}