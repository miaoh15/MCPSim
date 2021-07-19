/// \file MCPSteppingAction.hh
/// \brief Definition of the MCPSteppingAction class

#ifndef MCPSteppingAction_h
#define MCPSteppingAction_h 1

#include "MCPParameters.hh"

#include "G4UserSteppingAction.hh"
#include "globals.hh"

class MCPEventAction;

class G4LogicalVolume;

class MCPHistoManager;

/// Stepping action class
/// 

class MCPSteppingAction : public G4UserSteppingAction
{
  public:
    MCPSteppingAction(MCPEventAction* eventAction);
    virtual ~MCPSteppingAction();

    // method from the base class
    virtual void UserSteppingAction(const G4Step*);

  private:
    MCPEventAction*  fEventAction;
    MCPHistoManager* fHistoManager;

    MCPParameters* parameters;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif
