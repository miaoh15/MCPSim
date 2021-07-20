#ifndef MCPProcessManager_h
#define MCPProcessManager_h 1

#include "MCPHistoManager.hh"
#include "globals.hh"

#include "G4Track.hh"

#include <vector>
#include <string>

class MCPProcessManager{
    public:

    MCPProcessManager();
    ~MCPProcessManager();

    static MCPProcessManager* GetProcessManager();
    void BeginOfRunAction();
    void EndOfRunAction();
    void PreUserTrackingAction(const G4Track* track);
    void PostUserTrackingAction(const G4Track* track);
    void BeginOfEventAction();
    void EndOfEventAction();

    private:
    MCPHistoManager* fHistoManager;
    static MCPProcessManager* fProcessManager;
};

#endif
