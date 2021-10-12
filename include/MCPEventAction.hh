/// \file MCPEventAction.hh
/// \brief Definition of the MCPEventAction class

#ifndef MCPEventAction_h
#define MCPEventAction_h 1

#include "MCPHistoManager.hh"
#include "MCPProcessManager.hh"

#include "G4UserEventAction.hh"
#include "globals.hh"

#include "MCPParameters.hh"
class MCPRunAction;

/// Event action class
///

class MCPEventAction : public G4UserEventAction
{
  public:
    MCPEventAction();
    virtual ~MCPEventAction();

    virtual void BeginOfEventAction(const G4Event* event);
    virtual void EndOfEventAction(const G4Event* event);

  private:
    MCPProcessManager* fProcessManager;
	MCPParameters * fParameters;
	static G4int event_count;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif

    
