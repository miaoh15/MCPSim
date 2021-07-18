/// \file MCPSteppingAction.cc
/// \brief Implementation of the MCPSteppingAction class

#include "MCPSteppingAction.hh"
#include "MCPEventAction.hh"
#include "MCPDetectorConstruction.hh"

#include "MCPHistoManager.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4LogicalVolume.hh"
#include "G4UnitsTable.hh"

#include "TVector3.h"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPSteppingAction::MCPSteppingAction(MCPEventAction* eventAction)
: G4UserSteppingAction(),
  fEventAction(eventAction)
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPSteppingAction::~MCPSteppingAction()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPSteppingAction::UserSteppingAction(const G4Step* step)
{
    /*const MCPDetectorConstruction* detectorConstruction
      = static_cast<const MCPDetectorConstruction*>
        (G4RunManager::GetRunManager()->GetUserDetectorConstruction());*/

  G4Track* track = step->GetTrack();

  /*if(step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume()->GetName()=="target"
  &&step->GetPostStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume()->GetName()=="World"){
    pdg = track->GetParticleDefinition()->GetPDGEncoding();
    trackID = track->GetTrackID();
    momentumX = (track->GetMomentum()).getX();
    momentumY = (track->GetMomentum()).getY();
    momentumZ = (track->GetMomentum()).getZ();
  }*/
  /*if(step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume()->GetName()=="MCP"&&
  step->GetPostStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume()->GetName()=="MCP"){
    track->SetTrackStatus(fKillTrackAndSecondaries);
  }*/

  //cout<<"Material: "<<step->GetPostStepPoint()->GetPhysicalVolume()->GetLogicalVolume()->GetMaterial()->GetName()<<endl;
  //cout<<"Step Length: "<<step->GetStepLength()<<endl;
  //cout<<"Step Status: "<<step->GetPostStepPoint()->GetStepStatus()<<endl;
  cout<<"Energy deposited: "<<step->GetTotalEnergyDeposit()/CLHEP::eV<<endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

