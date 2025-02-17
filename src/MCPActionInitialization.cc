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
/// \file MCPActionInitialization.cc
/// \brief Implementation of the MCPActionInitialization class

#include "MCPActionInitialization.hh"
#include "MCPPrimaryGeneratorAction.hh"
#include "MCPRunAction.hh"
#include "MCPEventAction.hh"
#include "MCPSteppingAction.hh"
#include "MCPHistoManager.hh"
#include "MCPTrackingAction.hh"
#include "MCPStackingAction.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPActionInitialization::MCPActionInitialization()
 : G4VUserActionInitialization()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPActionInitialization::~MCPActionInitialization()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPActionInitialization::BuildForMaster() const
{ 
  MCPRunAction* runAction = new MCPRunAction();
  SetUserAction(runAction);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPActionInitialization::Build() const
{ 
  SetUserAction(new MCPPrimaryGeneratorAction);
  
  SetUserAction(new MCPRunAction());
  
  SetUserAction(new MCPEventAction());
  
  SetUserAction(new MCPSteppingAction());

  SetUserAction(new MCPTrackingAction());

  SetUserAction(new MCPStackingAction());
}  

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
