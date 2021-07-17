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
    cout<<"For test -2"<<endl;
    pManager->AddDiscreteProcess(SE);
}

