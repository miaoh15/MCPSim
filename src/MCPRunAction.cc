/// \file MCPRunAction.cc
/// \brief Implementation of the MCPRunAction class

#include "MCPRunAction.hh"
#include "MCPPrimaryGeneratorAction.hh"
#include "MCPDetectorConstruction.hh"
#include "MCPAnalysis.hh"
// #include "MCPRun.hh"

#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4AccumulableManager.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

#include "MCPHistoManager.hh"
#include "G4AnalysisManager.hh"
#include "globals.hh"

using namespace std;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPRunAction::MCPRunAction()
: G4UserRunAction()
  {
    fProcessManager = MCPProcessManager::GetProcessManager();
    auto rootManager = G4AnalysisManager::Instance();
    G4int ntupleID = rootManager->CreateNtuple("TrackMessage", "recording root");
    G4cout << "Penghuaxing Tuples ID is: " << ntupleID << G4endl;
    rootManager->CreateNtupleIColumn(0, "trackID");
    rootManager->CreateNtupleIColumn(0, "ParentID");
    rootManager->CreateNtupleDColumn(0, "positionX");
    rootManager->CreateNtupleDColumn(0, "positionY");
    rootManager->CreateNtupleDColumn(0, "positionZ");
    rootManager->CreateNtupleDColumn(0, "DeltaX");
    rootManager->CreateNtupleDColumn(0, "DeltaY");
    rootManager->CreateNtupleDColumn(0, "DeltaZ");
    rootManager->CreateNtupleDColumn(0, "Energy");
    rootManager->CreateNtupleDColumn(0, "VertexEnergy");
    rootManager->FinishNtuple(0);

    G4int TrackNtupleID = rootManager->CreateNtuple("TrackType", "record root and generate type");
    rootManager->CreateNtupleIColumn(1, "trackID");
    rootManager->CreateNtupleIColumn(1, "GenType");
    rootManager->FinishNtuple(1);
  }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPRunAction::~MCPRunAction()
{
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPRunAction::BeginOfRunAction(const G4Run* aRun)
{ 
  fProcessManager->BeginOfRunAction(aRun);
  auto rootManager = G4AnalysisManager::Instance();
  rootManager->OpenFile("Tracking.root");
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPRunAction::EndOfRunAction(const G4Run*)
{
  fProcessManager->EndOfRunAction();
  auto rootManager = G4AnalysisManager::Instance();
  rootManager->Write();
  rootManager->CloseFile();
}

