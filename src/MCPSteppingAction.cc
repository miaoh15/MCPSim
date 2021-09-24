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
#include "G4SystemOfUnits.hh"

#include "TVector3.h"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPSteppingAction::MCPSteppingAction(MCPEventAction* eventAction)
: G4UserSteppingAction(),
  fEventAction(eventAction)
{
  parameters = MCPParameters::GetParameters();
}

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

  if(parameters->Verbose>=4){
    cout<<"Step Length: "<<step->GetStepLength()<<endl;
    //cout<<"Energy deposited: "<<step->GetTotalEnergyDeposit()/CLHEP::eV<<endl;
    cout<<"Step Energy: "<<track->GetKineticEnergy()/eV<<endl;
  }
  
  if(step->GetTrack()->GetTrackID() > parameters->m_MaxTracks){
    track->SetTrackStatus(fStopAndKill);
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

