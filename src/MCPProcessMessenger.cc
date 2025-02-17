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
#include "MCPProcessMessenger.hh"
#include "MCPProcessManager.hh"
#include "G4StateManager.hh"

MCPProcessMessenger::MCPProcessMessenger(MCPProcessManager * pro)
    :G4UImessenger(),
    processmanager(pro)
{
    prodir = new G4UIdirectory("/process/");
    prodir->SetGuidance("Process Setup");

    RootSeed = new G4UIcmdWithAnInteger("/process/rootseed", this);
    RootSeed->SetGuidance("Set Root Random Seed");
    RootSeed->SetParameterName("rootseed", true, false);
    RootSeed->SetDefaultValue(-1);
    RootSeed->AvailableForStates(G4State_PreInit);
    
    G4Seed = new G4UIcmdWithAnInteger("/process/g4seed", this);
    G4Seed->SetGuidance("Set G4Random:SetSeed() Method seed");
    G4Seed->SetParameterName("g4seed", true, false);
    G4Seed->SetDefaultValue(-1);
    G4Seed->AvailableForStates(G4State_PreInit);

    RootFileName = new G4UIcmdWithAString("/process/rootname", this);
    RootFileName->SetGuidance("Set Root File Name");
    RootFileName->SetParameterName("rootname", true, false);
    RootFileName->SetDefaultValue("output.root");
    G4Seed->AvailableForStates(G4State_PreInit);
}

MCPProcessMessenger::~MCPProcessMessenger()
{
    delete prodir;
    delete RootSeed;
    delete G4Seed;
    delete RootFileName;
}

void MCPProcessMessenger::SetNewValue(G4UIcommand * cmd, G4String newValue)
{
    if (cmd == RootSeed)
    {
        processmanager->SetRootSeed(RootSeed->GetNewIntValue(newValue));
    }
    if (cmd == G4Seed)
    {
        processmanager->SetG4Seed(G4Seed->GetNewIntValue(newValue));
    }
    if (cmd == RootFileName)
    {
        processmanager->SetRootFileName(newValue);
    }

}