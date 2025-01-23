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
#include "G4SystemOfUnits.hh"
#include "G4GeneralParticleSource.hh"

#include "TF1.h"
#include "TRandom.h"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPPrimaryGeneratorAction::MCPPrimaryGeneratorAction()
: G4VUserPrimaryGeneratorAction(), fParticleGun(nullptr), fParticleSource(nullptr)
{
  parameters = MCPParameters::GetParameters();

  random = MCPRandomSvc::GetRandomSvc()->GetRandomROOT();
  G4int n_particle = 1;

  // default particle kinematic
  G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
  G4String particleName = parameters->m_particle;
  G4ParticleDefinition* particle
    = particleTable->FindParticle(particleName);

  if (parameters->m_source_type == "Gun") {
    fParticleGun  = new G4ParticleGun(n_particle);
    fParticleGun->SetParticleDefinition(particle);
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0.,0.,1.));
    fParticleGun->SetParticleEnergy(parameters->m_energy);
  }
  if (parameters->m_source_type == "GPS") {
    fParticleSource = new G4GeneralParticleSource();
  }

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPPrimaryGeneratorAction::~MCPPrimaryGeneratorAction()
{
  if (fParticleGun)
    delete fParticleGun;
  if (fParticleSource)
    delete fParticleSource;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
    G4cout << "2 Penghuaxing Using General Particle Source" << G4endl;
  if(parameters->m_model_for_dev){
    G4double theta = random->Uniform(-CLHEP::pi/2., CLHEP::pi/2.);
  }
  
  G4double preEnergy = random->Uniform(0., 10000.)*CLHEP::eV;
  if (fParticleGun)
  {
    fParticleGun->SetParticleEnergy(preEnergy);
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0, 0, -1));

    fParticleGun->SetParticlePosition(G4ThreeVector(0, 1.0*cm, 7 * cm));
  }

  if(parameters->m_source_type == "Gun")
    fParticleGun->GeneratePrimaryVertex(anEvent);
  if(parameters->m_source_type == "GPS")
    fParticleSource->GeneratePrimaryVertex(anEvent);

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

