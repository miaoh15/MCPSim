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
/// \file MCPRunAction.hh
/// \brief Definition of the MCPRunAction class

#ifndef MCPRunAction_h
#define MCPRunAction_h 1

#include "MCPProcessManager.hh"

#include "G4UserRunAction.hh"
#include "G4Accumulable.hh"
#include "globals.hh"

#include <vector>
#include <string>

using namespace std;

class G4Run;
class MCPHistoManager;

/// Run action class
///
/// In EndOfRunAction(), it calculates the dose in the selected volume 
/// from the energy deposit accumulated via stepping and event actions.
/// The computed dose is then printed on the screen.

class MCPRunAction : public G4UserRunAction
{
  public:
    MCPRunAction();
    virtual ~MCPRunAction();

    // virtual G4Run* GenerateRun();
    virtual void BeginOfRunAction(const G4Run*);
    virtual void   EndOfRunAction(const G4Run*);

  private:
    MCPHistoManager* fHistoManager;
    MCPProcessManager* fProcessManager;
};

#endif

