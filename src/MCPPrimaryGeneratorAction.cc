/// \file MCPPrimaryGeneratorAction.cc
/// \brief Implementation of the MCPPrimaryGeneratorAction class
#include "MCPAnalysis.hh"
#include "MCPPrimaryGeneratorAction.hh"
#include "MCPParameters.hh"

#include "G4LogicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4Box.hh"
#include "G4RunManager.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "Randomize.hh"
#include "G4SystemOfUnits.hh"

#include "TF1.h"
#include "TRandom.h"
#include <cmath>
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPPrimaryGeneratorAction::MCPPrimaryGeneratorAction()
: G4VUserPrimaryGeneratorAction(),
  fParticleGun(0),distance(0)
{
  parameters = MCPParameters::GetParameters();

  G4int n_particle = 1;
  fParticleGun  = new G4ParticleGun(n_particle);

  // default particle kinematic
  G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
  G4String particleName = parameters->m_particle;
  G4ParticleDefinition* particle
    = particleTable->FindParticle(particleName);
  fParticleGun->SetParticleDefinition(particle);
  //set particle source position
  distance = 1.5*cm;
  G4ThreeVector S_position = G4ThreeVector(distance*std::sin(theta)*std::cos(phi),distance*std::sin(theta)*std::sin(phi),distance*std::cos(theta));
 // 
  fParticleGun->SetParticleMomentumDirection(-S_position);
  fParticleGun->SetParticlePosition(S_position);
  fParticleGun->SetParticleEnergy(parameters->m_energy);
  random = new TRandom();
  random->SetSeed(clock());

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPPrimaryGeneratorAction::~MCPPrimaryGeneratorAction()
{
  delete fParticleGun;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
  TF1* rho = new TF1("rho", "x", 0, parameters->m_hole_radius);

  G4double R = rho->GetRandom(0, parameters->m_hole_radius);
  G4double x, y;
  random->Circle(x,y,R);
  G4double primary_energy = random->Uniform(0,1e4) *eV;
  parameters->f_primaryE = primary_energy;
  fParticleGun->SetParticleEnergy(primary_energy);

  //fParticleGun->SetParticlePosition(G4ThreeVector(x,-(parameters->m_MCP_thickness/2)*tan(CLHEP::pi*parameters->m_hole_rotate/180)+y,parameters->m_positionZ));

  fParticleGun->GeneratePrimaryVertex(anEvent);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

