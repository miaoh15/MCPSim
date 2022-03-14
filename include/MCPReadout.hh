#ifndef MCPReadout_h
#define MCPReadout_h 1

#include "G4VSensitiveDetector.hh"
#include "MCPProcessManager.hh"

class MCPReadout : public G4VSensitiveDetector{
    public:
    MCPReadout(G4String name);
    ~MCPReadout();

    virtual void Initialize(G4HCofThisEvent* );
    virtual G4bool ProcessHits(G4Step* , G4TouchableHistory* );
    virtual void EndOfEvent(G4HCofThisEvent* );

    private:
    MCPProcessManager* fProcessManager;
};

#endif