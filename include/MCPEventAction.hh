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
/// \file MCPEventAction.hh
/// \brief Definition of the MCPEventAction class

#ifndef MCPEventAction_h
#define MCPEventAction_h 1

#include "MCPHistoManager.hh"
#include "MCPProcessManager.hh"

#include "G4UserEventAction.hh"
#include "globals.hh"

class MCPRunAction;

/// Event action class
///

class MCPEventAction : public G4UserEventAction
{
  public:
    MCPEventAction();
    virtual ~MCPEventAction();

    virtual void BeginOfEventAction(const G4Event* event);
    virtual void EndOfEventAction(const G4Event* event);

  private:
    MCPProcessManager* fProcessManager;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif

    
