/// \file MCPRunAction.cc
/// \brief Implementation of the MCPRunAction class

#include "MCPRunAction.hh"
#include "MCPPrimaryGeneratorAction.hh"
#include "MCPDetectorConstruction.hh"
#include "MCPAnalysis.hh"
// #include "MCPRun.hh"

#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4AccumulableManager.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

#include "MCPHistoManager.hh"

using namespace std;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPRunAction::MCPRunAction()
: G4UserRunAction()
  {
    fProcessManager = MCPProcessManager::GetProcessManager();
  }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPRunAction::~MCPRunAction()
{
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPRunAction::BeginOfRunAction(const G4Run* aRun)
{ 
  fProcessManager->BeginOfRunAction(aRun);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPRunAction::EndOfRunAction(const G4Run*)
{
  fProcessManager->EndOfRunAction();
}

