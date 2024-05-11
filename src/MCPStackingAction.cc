#include "MCPStackingAction.hh"
#include "MCPSteppingAction.hh"

#include "G4SDManager.hh"
#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4HCofThisEvent.hh"
#include "G4Track.hh"
#include "G4TrackStatus.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTypes.hh"
#include "G4SystemOfUnits.hh"
#include "G4ios.hh"

using namespace std;

MCPStackingAction::MCPStackingAction()
{
        parameters = MCPParameters::GetParameters();
}

MCPStackingAction::~MCPStackingAction()
{;}

G4ClassificationOfNewTrack MCPStackingAction::ClassifyNewTrack(const G4Track * aTrack)
{
        G4ClassificationOfNewTrack classification = fUrgent;
        //  if(aTrack->GetTrackID()>parameters->m_MaxTracks && parameters->m_MaxTracks>0) {
       if(aTrack->GetTrackID()>1000) {
                classification = fWaiting;
        }
        return classification;
}

void MCPStackingAction::NewStage(){
    stackManager->clear();
}