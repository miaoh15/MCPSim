#ifndef MCPProcessManager_h
#define MCPProcessManager_h 1

#include "MCPHistoManager.hh"
#include "MCPParameters.hh"

#include "globals.hh"

#include "G4Track.hh"

#include <vector>
#include <string>

#include "MCPProcessMessenger.hh"

class MCPRandomSvc;

class MCPProcessManager{
    public:

    MCPProcessManager();
    ~MCPProcessManager();

    static MCPProcessManager* GetProcessManager();
    void BeginOfRunAction(const G4Run* aRun);
    void EndOfRunAction();
    void PreUserTrackingAction(const G4Track* track);
    void PostUserTrackingAction(const G4Track* track);
    void BeginOfEventAction();
    void EndOfEventAction();
    void UserSteppingAction(const G4Step* );
    G4bool ProcessHits(G4Step*);
    // Messenger Mothed
    void SetRootSeed(int seed);
    void SetG4Seed(int seed);
    void SetRootFileName(G4String file_name);

    void FillSEY(G4double ERSEY, G4double RDSEY, G4double TSSEY);

    private:
    MCPHistoManager* fHistoManager;
    MCPParameters* parameters;
    static MCPProcessManager* fProcessManager;

    G4String root_file_name;
    MCPProcessMessenger* ProMessenger;

    MCPRandomSvc * random;
    G4int event_random;
    G4int eventid;
};

#endif
