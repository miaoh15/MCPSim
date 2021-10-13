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

#include "MCPAnalysis.hh"
using namespace std;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4int MCPRunAction::count = 0;//initial static var, in order to count the number of Run Action

MCPRunAction::MCPRunAction()
: G4UserRunAction()
  {
    fProcessManager = MCPProcessManager::GetProcessManager();
	auto analysisManager = G4AnalysisManager::Instance();
	analysisManager->SetVerboseLevel(1);
	//multithread condatio	
	//analysisManager->SetNtupleMerging(true);
	
	//NtupleID 0
	analysisManager->CreateNtuple("platform","platform collection data");
	analysisManager->CreateNtupleDColumn("KineticEnergy");		//columeid 0
	analysisManager->CreateNtupleIColumn("Charge");				//columeid 1
	analysisManager->CreateNtupleDColumn("X_Pos");				//columeid 2
	analysisManager->CreateNtupleDColumn("Y_Pos");				//columeid 3
	analysisManager->CreateNtupleDColumn("Z_Pos");				//columeid 4
	analysisManager->FinishNtuple();
	//NtupleID 1
	analysisManager->CreateNtuple("SEY","Primary Particle Energy and Yield");
	analysisManager->CreateNtupleDColumn("PrimaryEnergy");		//columeid 0
	analysisManager->CreateNtupleDColumn("theta");				//columeid 1
	analysisManager->CreateNtupleDColumn("phi");				//columeid 2
	analysisManager->CreateNtupleIColumn("Yield");				//columeid 3
	analysisManager->FinishNtuple();
  }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPRunAction::~MCPRunAction()
{
	delete G4AnalysisManager::Instance();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPRunAction::BeginOfRunAction(const G4Run* aRun)
{ 
  fProcessManager->BeginOfRunAction(aRun);
  auto analysisManager = G4AnalysisManager::Instance();
  analysisManager->OpenFile("platform_data");
  G4cout << "Penghuaxing the Begin of Run Action || number is: " << count << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPRunAction::EndOfRunAction(const G4Run*)
{
  fProcessManager->EndOfRunAction();
  auto analysisManager = G4AnalysisManager::Instance();
  analysisManager->Write();
  analysisManager->CloseFile();
  G4cout << "Penghuaxing the End of Run Action || number is: " << count << G4endl;
  count++ ;
}

