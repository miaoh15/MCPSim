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
//define pi
G4double Pi = 3.1415926;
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
  //set spherical coordinate theta and phi
  G4double theta = 0;
  G4double phi = 0;
  parameters->f_theta = theta;
  parameters->f_phi = phi;
  //x=r*cos(phi)*sin(theta)
  //y=r*sin(phi)*sin(theta)
  //z=r*cos(theta)
  G4ThreeVector S_position = G4ThreeVector(distance*std::sin(theta)*std::cos(phi),distance*std::sin(theta)*std::sin(phi),distance*std::cos(theta));
  fParticleGun->SetParticleMomentumDirection(-S_position);
  fParticleGun->SetParticlePosition(S_position);
  random = new TRandom();
  random->SetSeed(clock());

  //define gunmod
  mod = SEPTROMETER;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPPrimaryGeneratorAction::~MCPPrimaryGeneratorAction()
{
  delete fParticleGun;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
  //TF1* rho = new TF1("rho", "x", 0, parameters->m_hole_radius);

  //G4double R = rho->GetRandom(0, parameters->m_hole_radius);
  //G4double x, y;
  //random->Circle(x,y,R);
  if (mod == SEY_ENERGY)
  {
		G4double primary_energy = random->Uniform(0,1e4) *eV;
		parameters->f_primaryE = primary_energy;
		parameters->f_theta= 0;
		parameters->f_phi = 0;
		fParticleGun->SetParticleEnergy(primary_energy);
		//fParticleGun->SetParticlePosition(G4ThreeVector(x,-(parameters->m_MCP_thickness/2)*tan(CLHEP::pi*parameters->m_hole_rotate/180)+y,parameters->m_positionZ));
		fParticleGun->GeneratePrimaryVertex(anEvent);
  }
  else if(mod == SEY_ANGLE)
  {
	  //Any theta (0,pi/2) any phi (0,2*pi) to gun particle
		G4double theta = random->Uniform(0,Pi/2);
		//G4double theta = 15 * Pi/180; 
		G4double phi = random->Uniform(0,2*Pi);
		G4double energy = 100 * eV;
		parameters->f_primaryE = energy;
		parameters->f_theta = theta;
		parameters->f_phi = phi;
		G4ThreeVector S_position = 
			G4ThreeVector(distance*sin(theta)*cos(phi),distance*sin(theta)*sin(phi),distance*cos(theta));
		fParticleGun->SetParticleMomentumDirection(-S_position);
		fParticleGun->SetParticlePosition(S_position);
		fParticleGun->SetParticleEnergy(energy);
		fParticleGun->GeneratePrimaryVertex(anEvent);
  }
  else
  {
	  parameters->f_primaryE = 100 * eV;
	  fParticleGun->SetParticleEnergy(parameters->f_primaryE);
	  fParticleGun->GeneratePrimaryVertex(anEvent);
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

