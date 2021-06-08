/// \file MCPEventAction.cc
/// \brief Implementation of the MCPEventAction class

#include "MCPEventAction.hh"
#include "MCPRunAction.hh"
#include "MCPHistoManager.hh"
#include "MCPProcessManager.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPEventAction::MCPEventAction(MCPRunAction* runAction)
: G4UserEventAction(),
  fRunAction(runAction)
{
    fProcessManager = MCPProcessManager::GetProcessManager();
} 

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPEventAction::~MCPEventAction()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPEventAction::BeginOfEventAction(const G4Event*)
{
    fProcessManager->BeginOfEventAction();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPEventAction::EndOfEventAction(const G4Event*)
{
    fProcessManager->EndOfEventAction();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
