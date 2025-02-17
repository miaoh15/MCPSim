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
#ifndef MCPReadout_h
#define MCPReadout_h 1

#include "G4VSensitiveDetector.hh"
#include "MCPProcessManager.hh"

class MCPReadout : public G4VSensitiveDetector{
    public:
    MCPReadout(G4String name);
    ~MCPReadout();

    virtual void Initialize(G4HCofThisEvent* );
    virtual G4bool ProcessHits(G4Step* , G4TouchableHistory* );
    virtual void EndOfEvent(G4HCofThisEvent* );

    private:
    MCPProcessManager* fProcessManager;
};

#endif