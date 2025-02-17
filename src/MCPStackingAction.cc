/* ====================================================================
* This program is free software: you can redistribute it and/or modify 
* it under the terms of the GNU General Public License as published by 
* the Free Software Foundation, either version 3 of the License, or 
* (at your option) any later version.
* 
* This program is distributed in the hope that it will be useful, 
* but WITHOUT ANY WARRANTY; without even the implied warranty of 
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the 
* GNU General Public License for more details.
* 
* You should have received a copy of the GNU General Public License 
* along with this program. If not, see <https://www.gnu.org/licenses/>.
* ======================================================================
* 
* Author: Huaxing Peng
* Email: penghuaxing@ihep.ac.cn
* Author: Han Miao
* Email: miaohan@ihep.ac.cn
*/ 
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