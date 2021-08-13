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

    fSecEleYield = new MCPSecEleYield();

    const MCPDetectorConstruction* detectorConstruction = new MCPDetectorConstruction();
    fDetConstruction = detectorConstruction;

    parameters = new MCPParameters();
}

MCPTrackingAction::~MCPTrackingAction(){}

void MCPTrackingAction::PreUserTrackingAction(const G4Track* track){

    cout<<"*****************Track*********************"<<endl;

    fProcessManager->PreUserTrackingAction(track);

    if(track->GetCreatorProcess() != NULL) {
        cout<<"Process: "<<track->GetCreatorProcess()->GetProcessName()<<endl;
    }
    cout<<"TrackID: "<<track->GetTrackID()<<endl;
    cout<<"Energy: "<<track->GetKineticEnergy()/eV<<endl;
}

void MCPTrackingAction::PostUserTrackingAction(const G4Track* track){
    fProcessManager->PostUserTrackingAction(track);

    if(track->GetTrackID()!=1){

    G4ThreeVector position = track->GetStep()->GetPostStepPoint()->GetPosition();
    G4ThreeVector momentum = track->GetMomentum();
    G4double theta = momentum.angle(-GetNormalDirection(position));

    G4double energy = track->GetKineticEnergy();
    G4double coefficient = exp(-parameters->m_LoverLambda*(1-cos(theta)));
    G4double ERInitYield = coefficient*fSecEleYield->GetYieldER(energy);
    G4double RDInitYield = coefficient*fSecEleYield->GetYieldRD(energy);
    G4double TSInitYield = coefficient*fSecEleYield->GetYieldTS(energy);

    fProcessManager->FillSEY(ERInitYield, RDInitYield, TSInitYield);
    }
}

G4ThreeVector MCPTrackingAction::GetNormalDirection(G4ThreeVector x0){

    G4ThreeVector x1 = G4ThreeVector(0.,0.,0.);
    G4ThreeVector x2 = x1+fDetConstruction->AxisDirection;
    G4double k = -((x1.x()-x0.x())*(x2.x()-x1.x())+(x1.y()-x0.y())*(x2.y()-x1.y())+(x1.z()-x0.z())*(x2.z()-x1.z()))/((x2.x()-x1.x())*(x2.x()-x1.x())+(x2.y()-x1.y())*(x2.y()-x1.y())+(x2.z()-x1.z())*(x2.z()-x1.z()));
    G4ThreeVector xN = G4ThreeVector(k*(x2.x()-x1.x())+x1.x(), k*(x2.y()-x1.y())+x1.y(), k*(x2.z()-x1.z())+x1.z());

    return xN-x0;
}