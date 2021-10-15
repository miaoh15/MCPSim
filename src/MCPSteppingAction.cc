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
  fProcessManager->UserSteppingAction(step);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

