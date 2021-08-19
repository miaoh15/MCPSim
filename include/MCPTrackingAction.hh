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

class MCPTrackingAction : public G4UserTrackingAction {

    public:
        MCPTrackingAction(MCPRunAction* runAction);
        ~MCPTrackingAction();

        void PreUserTrackingAction(const G4Track*);
        void PostUserTrackingAction(const G4Track*);

        G4ThreeVector GetNormalDirection(G4ThreeVector position);
    
    private:
        MCPRunAction* fRunAction;
        MCPProcessManager* fProcessManager;
        MCPHistoManager* fHistoManager;

        MCPSecEleYield* fSecEleYield;
        const MCPDetectorConstruction* fDetConstruction;
        MCPParameters* parameters;
};

#endif