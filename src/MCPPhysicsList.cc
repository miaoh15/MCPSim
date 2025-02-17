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
#include "MCPPhysicsList.hh"
#include "MCPEmProcess.hh"

#include <iomanip>
#include "globals.hh"
#include "G4ios.hh"
#include "G4ProcessManager.hh"
#include "G4ProcessVector.hh"
#include "G4ParticleTypes.hh"
#include "G4ParticleTable.hh"
#include "G4Material.hh"
#include "G4MaterialTable.hh"
#include "G4DecayPhysics.hh"
#include "G4EmStandardPhysics.hh"
#include "G4EmStandardPhysics_option4.hh"
#include "G4EmExtraPhysics.hh"
#include "G4IonPhysics.hh"
#include "G4StoppingPhysics.hh"
#include "G4HadronElasticPhysics.hh"
#include "G4NeutronTrackingCut.hh"
#include "G4HadronPhysicsFTFP_BERT.hh"

MCPPhysicsList::MCPPhysicsList(G4int ver) : G4VModularPhysicsList(){

    parameters = MCPParameters::GetParameters();

   // default cut value  (1.0mm) 
   // defaultCutValue = 1.0*CLHEP::mm;
   G4cout << "<<< Geant4 Physics List simulation engine: FTFP_BERT"<<G4endl;
   G4cout <<G4endl;
   this->defaultCutValue = 0.7*CLHEP::mm;  
   this->SetVerboseLevel(ver);

   if(parameters->m_EMProcess){
  
  // EM Physics
  if(parameters->m_EMOption == 0){
   RegisterPhysics( new G4EmStandardPhysics(ver));
  }
  else if(parameters->m_EMOption == -1){
      RegisterPhysics( new MCPEmProcess());
  }
   }
  
   // Synchroton Radiation & GN Physics
   RegisterPhysics( new G4EmExtraPhysics(ver) );
  
   // Decays 
   RegisterPhysics( new G4DecayPhysics(ver) );
  
    // Hadron Elastic scattering
   RegisterPhysics( new G4HadronElasticPhysics(ver) );
  
    // Hadron Physics
   RegisterPhysics(  new G4HadronPhysicsFTFP_BERT(ver));
  
   // Stopping Physics
   RegisterPhysics( new G4StoppingPhysics(ver) );
  
   // Ion Physics
   RegisterPhysics( new G4IonPhysics(ver));
   
   // Neutron tracking cut
   RegisterPhysics( new G4NeutronTrackingCut(ver));
}

MCPPhysicsList::~MCPPhysicsList(){

}