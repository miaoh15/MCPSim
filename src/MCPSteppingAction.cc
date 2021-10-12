/// \file MCPSteppingAction.cc
/// \brief Implementation of the MCPSteppingAction class

#include "MCPSteppingAction.hh"
#include "MCPEventAction.hh"
#include "MCPDetectorConstruction.hh"
#include "G4RunManager.hh"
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

MCPSteppingAction::MCPSteppingAction()
: G4UserSteppingAction()
{
  fProcessManager = MCPProcessManager::GetProcessManager();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPSteppingAction::~MCPSteppingAction()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPSteppingAction::UserSteppingAction(const G4Step* step)
{
	G4cout << "penghuaxing Step acion start !!" << G4endl;
  fProcessManager->UserSteppingAction(step);
  G4ThreeVector pre_pos = step->GetPreStepPoint()->GetPosition();
  G4ThreeVector post_pos= step->GetPostStepPoint()->GetPosition();
 // these code to track the step position; because the det inner radus is 2cm, out radius is 2.2cm, 
 // the reaction point is 0cm. So we can find out which segment is 
 // through the prestep position and poststep position
  G4cout << "penghuaxing step message || Pre_vect_R " << sqrt(pre_pos.x()*pre_pos.x()+pre_pos.y()*pre_pos.y()+pre_pos.z()*pre_pos.z())/(1*cm) << " cm" << G4endl;
  G4cout << "penghuaxing step message || Post_vect_R " << sqrt(post_pos.x()*post_pos.x()+post_pos.y()*post_pos.y()+post_pos.z()*post_pos.z())/(1*cm) << " cm" << G4endl;
  G4cout << "penghuaxing step message || KineticEnergy pre || post  " << step->GetPreStepPoint()->GetKineticEnergy()/(1*eV)<< " eV || "<< step->GetPostStepPoint()->GetKineticEnergy()/(1*eV)  << " eV"<< G4endl;
  G4cout << "penghuaxing step message || Particle Name " << step->GetTrack()->GetParticleDefinition()->GetParticleName() << G4endl;
	G4cout << "penghuaxing Step acion end!!" << G4endl;

	const MCPDetectorConstruction * detectorconstruction = static_cast<const MCPDetectorConstruction * > (G4RunManager::GetRunManager()->GetUserDetectorConstruction());
	G4LogicalVolume * detlogicvolume = detectorconstruction->GetPlatformDetector();
	//when particle out of detector , kill it
	G4LogicalVolume * presteppoint_volume = step->GetPreStepPoint()->GetTouchable()->GetVolume()->GetLogicalVolume();
	if(detlogicvolume==presteppoint_volume)
	{
		// when the particle out of the det, we kill it
		step->GetTrack()->SetTrackStatus(fStopAndKill);
	}

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

