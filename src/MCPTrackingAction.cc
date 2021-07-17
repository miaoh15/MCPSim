#include "MCPTrackingAction.hh"
#include "MCPAnalysis.hh"
#include "MCPEventAction.hh"
#include "MCPSecEleYield.hh"

#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4Track.hh"

using namespace CLHEP;
using namespace std;

MCPTrackingAction::MCPTrackingAction(MCPRunAction* runAction)
: fRunAction(runAction)
{
    fProcessManager = MCPProcessManager::GetProcessManager();
}

MCPTrackingAction::~MCPTrackingAction(){}

void MCPTrackingAction::PreUserTrackingAction(const G4Track* track){
    cout<<"*****************Track*********************"<<endl;
    fProcessManager->PreUserTrackingAction(track);
    if(track->GetCreatorProcess() != NULL) {
        cout<<"Process: "<<track->GetCreatorProcess()->GetProcessName()<<endl;
        cout<<"Initial position: "<<track->GetVertexPosition().z()<<endl;
    }
    cout<<"TrackID: "<<track->GetTrackID()<<endl;
    //cout<<"PDG: "<<track->GetParticleDefinition()->GetPDGEncoding()<<endl;
    cout<<"Energy: "<<track->GetKineticEnergy()/eV<<endl;
}

void MCPTrackingAction::PostUserTrackingAction(const G4Track* /*track*/){
}