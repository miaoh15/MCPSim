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
    fHistoManager = MCPHistoManager::GetHistoManager();

    fSecEleYield = new MCPSecEleYield();

    const MCPDetectorConstruction* detectorConstruction = new MCPDetectorConstruction();
    fDetConstruction = detectorConstruction;

    parameters = MCPParameters::GetParameters();
}

MCPTrackingAction::~MCPTrackingAction(){}

void MCPTrackingAction::PreUserTrackingAction(const G4Track* track){

    if(parameters->Verbose>=3) cout<<"*****************Track*********************"<<endl;

    if(track->GetTrackID()%100000 == 0) cout<<"The "<<track->GetTrackID()<<"th track."<<endl;

    //if (track->GetTrackID() == 1) return;

    fProcessManager->PreUserTrackingAction(track);

    G4ThreeVector x0 = track->GetVertexPosition();
    fHistoManager->FillAngle(track->GetVertexMomentumDirection().angle(GetNormalDirection(x0)));

    if(track->GetCreatorProcess() != NULL) {
        if(parameters->Verbose>=3) cout<<"Process: "<<track->GetCreatorProcess()->GetProcessName()<<endl;
    }
    if(parameters->Verbose>=3){
        cout<<"TrackID: "<<track->GetTrackID()<<endl;
        cout<<"Energy: "<<track->GetKineticEnergy()/eV<<endl;
    }
}

void MCPTrackingAction::PostUserTrackingAction(const G4Track* track){

    //if(track->GetTrackID() == 1) return;
    
    fProcessManager->PostUserTrackingAction(track);

    G4ThreeVector x0 = track->GetPosition();
    fHistoManager->FillAngleIn(track->GetMomentum().angle(GetNormalDirection(x0)));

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