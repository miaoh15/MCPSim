/// \file MCPRunAction.hh
/// \brief Definition of the MCPRunAction class

#ifndef MCPRunAction_h
#define MCPRunAction_h 1

#include "MCPProcessManager.hh"

#include "G4UserRunAction.hh"
#include "G4Accumulable.hh"
#include "globals.hh"

#include <vector>
#include <string>

using namespace std;

class G4Run;
class MCPHistoManager;

/// Run action class
///
/// In EndOfRunAction(), it calculates the dose in the selected volume 
/// from the energy deposit accumulated via stepping and event actions.
/// The computed dose is then printed on the screen.

class MCPRunAction : public G4UserRunAction
{
  public:
    MCPRunAction();
    virtual ~MCPRunAction();

    // virtual G4Run* GenerateRun();
    virtual void BeginOfRunAction(const G4Run*);
    virtual void   EndOfRunAction(const G4Run*);

  private:
    MCPHistoManager* fHistoManager;
    MCPProcessManager* fProcessManager;
	static G4int count;

};

#endif

