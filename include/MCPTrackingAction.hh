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