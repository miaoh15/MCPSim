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
/// \file MCPSteppingAction.hh
/// \brief Definition of the MCPSteppingAction class

#ifndef MCPSteppingAction_h
#define MCPSteppingAction_h 1

#include "MCPParameters.hh"
#include "MCPProcessManager.hh"

#include "G4UserSteppingAction.hh"
#include "globals.hh"

class MCPEventAction;

class G4LogicalVolume;

class MCPHistoManager;

/// Stepping action class
/// 

class MCPSteppingAction : public G4UserSteppingAction
{
  public:
    MCPSteppingAction();
    virtual ~MCPSteppingAction();

    // method from the base class
    virtual void UserSteppingAction(const G4Step*);

  private:
    MCPProcessManager* fProcessManager;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif
