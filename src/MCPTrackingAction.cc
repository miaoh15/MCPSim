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
#include "MCPTrackingAction.hh"
#include "MCPAnalysis.hh"
#include "MCPEventAction.hh"
#include "MCPSecEleYield.hh"

#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4Track.hh"
#include "G4AnalysisManager.hh"

using namespace CLHEP;
using namespace std;

MCPTrackingAction::MCPTrackingAction()
{
    fProcessManager = MCPProcessManager::GetProcessManager();
}

MCPTrackingAction::~MCPTrackingAction(){}

void MCPTrackingAction::PreUserTrackingAction(const G4Track* track){
    fProcessManager->PreUserTrackingAction(track);
    PreTrackPosition = track->GetPosition();

}

void MCPTrackingAction::PostUserTrackingAction(const G4Track* track){

    //if(track->GetTrackID() == 1) return;
    
    fProcessManager->PostUserTrackingAction(track);
    DeltaTrack = track->GetPosition() - PreTrackPosition;

    auto rootManager = G4AnalysisManager::Instance();
    rootManager->FillNtupleIColumn(0, 0, track->GetTrackID());
    rootManager->FillNtupleIColumn(0, 1, track->GetParentID());
    rootManager->FillNtupleDColumn(0, 2, track->GetPosition().x());
    rootManager->FillNtupleDColumn(0, 3, track->GetPosition().y());
    rootManager->FillNtupleDColumn(0, 4, track->GetPosition().z());
    rootManager->FillNtupleDColumn(0, 5, DeltaTrack.x());
    rootManager->FillNtupleDColumn(0, 6, DeltaTrack.y());
    rootManager->FillNtupleDColumn(0, 7, DeltaTrack.z());
    rootManager->FillNtupleDColumn(0, 8,track->GetKineticEnergy());
    rootManager->FillNtupleDColumn(0, 9,track->GetVertexKineticEnergy());
    rootManager->AddNtupleRow(0);
}