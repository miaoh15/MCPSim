/// \file MCPEventAction.hh
/// \brief Definition of the MCPEventAction class

#ifndef MCPEventAction_h
#define MCPEventAction_h 1

#include "MCPHistoManager.hh"
#include "MCPProcessManager.hh"

#include "G4UserEventAction.hh"
#include "globals.hh"

class MCPRunAction;

/// Event action class
///

class MCPEventAction : public G4UserEventAction
{
  public:
    MCPEventAction(MCPRunAction* runAction);
    virtual ~MCPEventAction();

    virtual void BeginOfEventAction(const G4Event* event);
    virtual void EndOfEventAction(const G4Event* event);

  private:
    MCPRunAction* fRunAction;
    MCPHistoManager* fHistoManager;
    MCPProcessManager* fProcessManager;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif

    
