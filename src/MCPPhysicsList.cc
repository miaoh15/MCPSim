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