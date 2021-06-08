/// \file MCPActionInitialization.cc
/// \brief Implementation of the MCPActionInitialization class

#include "MCPActionInitialization.hh"
#include "MCPPrimaryGeneratorAction.hh"
#include "MCPRunAction.hh"
#include "MCPEventAction.hh"
#include "MCPSteppingAction.hh"
#include "MCPHistoManager.hh"
#include "MCPTrackingAction.hh"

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

  MCPRunAction* runAction = new MCPRunAction();
  SetUserAction(runAction);
  
  MCPEventAction* eventAction = new MCPEventAction(runAction);
  SetUserAction(eventAction);
  
  SetUserAction(new MCPSteppingAction(eventAction));

  SetUserAction(new MCPTrackingAction(runAction));
}  

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
