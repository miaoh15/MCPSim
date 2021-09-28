/// \file MCPActionInitialization.cc
/// \brief Implementation of the MCPActionInitialization class

#include "MCPActionInitialization.hh"
#include "MCPPrimaryGeneratorAction.hh"
#include "MCPRunAction.hh"
#include "MCPEventAction.hh"
#include "MCPSteppingAction.hh"
#include "MCPHistoManager.hh"
#include "MCPTrackingAction.hh"
#include "MCPStackingAction.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPActionInitialization::MCPActionInitialization()
 : G4VUserActionInitialization()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPActionInitialization::~MCPActionInitialization()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPActionInitialization::BuildForMaster() const
{ 
  MCPRunAction* runAction = new MCPRunAction();
  SetUserAction(runAction);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPActionInitialization::Build() const
{ 
  SetUserAction(new MCPPrimaryGeneratorAction);
  
  SetUserAction(new MCPRunAction());
  
  SetUserAction(new MCPEventAction());
  
  SetUserAction(new MCPSteppingAction());

  SetUserAction(new MCPTrackingAction());

  SetUserAction(new MCPStackingAction());
}  

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
