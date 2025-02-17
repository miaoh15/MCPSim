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
#include "MCPPhysicsConstructor.hh"
#include "MCPSecondaryElectron.hh"

#include "globals.hh"
#include "G4SystemOfUnits.hh"
#include "G4ProcessManager.hh"
#include "G4ProcessVector.hh"

#include "G4ParticleDefinition.hh"
#include "G4ParticleTypes.hh"
#include "G4ParticleTable.hh"
#include "G4MesonConstructor.hh"
#include "G4BaryonConstructor.hh"
#include "G4IonConstructor.hh"

#include "G4ios.hh"
#include "G4UserLimits.hh"

MCPPhysicsConstructor::MCPPhysicsConstructor() : G4VPhysicsConstructor(){
    ;
}

MCPPhysicsConstructor::~MCPPhysicsConstructor(){
    ;
}

void MCPPhysicsConstructor::ConstructParticle(){

}

void MCPPhysicsConstructor::ConstructProcess(){
    G4ParticleDefinition* particle = G4ParticleTable::GetParticleTable()->FindParticle("e-");
    G4ProcessManager* pManager = particle->GetProcessManager();
    MCPSecondaryElectron* SE = new MCPSecondaryElectron();
    pManager->AddDiscreteProcess(SE);
}

