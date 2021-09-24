#include "MCPTrackingAction.hh"
#include "MCPAnalysis.hh"
#include "MCPEventAction.hh"
#include "MCPSecEleYield.hh"

#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4Track.hh"

using namespace CLHEP;
using namespace std;

MCPTrackingAction::MCPTrackingAction()
{
    fProcessManager = MCPProcessManager::GetProcessManager();
}

MCPTrackingAction::~MCPTrackingAction(){}

void MCPTrackingAction::PreUserTrackingAction(const G4Track* track){
    fProcessManager->PreUserTrackingAction(track);
}

void MCPTrackingAction::PostUserTrackingAction(const G4Track* track){

    //if(track->GetTrackID() == 1) return;
    
    fProcessManager->PostUserTrackingAction(track);
}