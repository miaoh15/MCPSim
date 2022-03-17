/// \file MCPPrimaryGeneratorAction.cc
/// \brief Implementation of the MCPPrimaryGeneratorAction class

#include "MCPPrimaryGeneratorAction.hh"
#include "MCPParameters.hh"
#include "MCPRandomSvc.hh"

#include "G4LogicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4Box.hh"
#include "G4RunManager.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "Randomize.hh"

#include "TF1.h"
#include "TRandom.h"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPPrimaryGeneratorAction::MCPPrimaryGeneratorAction()
: G4VUserPrimaryGeneratorAction(),
  fParticleGun(0)
{
  parameters = MCPParameters::GetParameters();

  random = MCPRandomSvc::GetRandomSvc()->GetRandomROOT();

  G4int n_particle = 1;
  fParticleGun  = new G4ParticleGun(n_particle);

  // default particle kinematic
  G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
  G4String particleName = parameters->m_particle;
  G4ParticleDefinition* particle
    = particleTable->FindParticle(particleName);
  fParticleGun->SetParticleDefinition(particle);
  fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0.,0.,1.));
  fParticleGun->SetParticleEnergy(parameters->m_energy);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPPrimaryGeneratorAction::~MCPPrimaryGeneratorAction()
{
  delete fParticleGun;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
  if(parameters->m_model_for_dev){
    G4double preEnergy = random->Uniform(0., 10000.)*CLHEP::eV;
    fParticleGun->SetParticleEnergy(preEnergy);

    G4double theta = random->Uniform(-CLHEP::pi/2., CLHEP::pi/2.);
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0.,sin(theta),cos(theta)));
  }
  
  TF1* rho = new TF1("rho", "x", 0, parameters->m_hole_radius);

  G4double R = rho->GetRandom(0, parameters->m_hole_radius, random, nullptr);
  G4double x, y;
  random->Circle(x,y,R);

  fParticleGun->SetParticlePosition(G4ThreeVector(x,-(parameters->m_MCP_thickness/2)*tan(CLHEP::pi*parameters->m_hole_rotate/180)+y,parameters->m_positionZ));

  if(parameters->m_model_for_dev) fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -parameters->m_detector_thick/2.-0.1*CLHEP::mm));

  fParticleGun->GeneratePrimaryVertex(anEvent);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

