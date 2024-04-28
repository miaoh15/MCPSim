#ifndef MCPTrackingAction_h
#define MCPTrackingAction_h 1

#include "MCPHistoManager.hh"
#include "MCPRunAction.hh"
#include "MCPProcessManager.hh"
#include "MCPSecEleYield.hh"
#include "MCPDetectorConstruction.hh"
#include "MCPParameters.hh"

#include "G4UserTrackingAction.hh"
#include "globals.hh"
#include "G4ThreeVector.hh"

class MCPTrackingAction : public G4UserTrackingAction {

    public:
        MCPTrackingAction();
        ~MCPTrackingAction();

        void PreUserTrackingAction(const G4Track*);
        void PostUserTrackingAction(const G4Track*);
    
    private:
        MCPProcessManager* fProcessManager;
        G4ThreeVector DeltaTrack;
        G4ThreeVector PreTrackPosition;
};

#endif