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

using namespace std;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPRunAction::MCPRunAction()
: G4UserRunAction()
  {
    G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();

    analysisManager->CreateNtuple("MCP","event");
    analysisManager->CreateNtupleDColumn("Px");
    analysisManager->CreateNtupleDColumn("Py");
    analysisManager->CreateNtupleDColumn("Pz");
    analysisManager->CreateNtupleDColumn("Posx");
    analysisManager->CreateNtupleDColumn("Posy");
    analysisManager->CreateNtupleDColumn("Posz");
    analysisManager->CreateNtupleDColumn("P");
    analysisManager->FinishNtuple();

    fProcessManager = MCPProcessManager::GetProcessManager();
  }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPRunAction::~MCPRunAction()
{
  delete G4AnalysisManager::Instance();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPRunAction::BeginOfRunAction(const G4Run* aRun)
{ 
  G4cout << "### Run " << aRun->GetRunID() << " start." << G4endl;

  fProcessManager->BeginOfRunAction();
  G4Random::setTheSeed(clock());

  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
  G4String fileName = "MCP_data";
  analysisManager->OpenFile(fileName);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPRunAction::EndOfRunAction(const G4Run*)
{

  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
  analysisManager->Write();
  analysisManager->CloseFile();

  fProcessManager->EndOfRunAction();
}

