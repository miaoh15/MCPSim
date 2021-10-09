/// \file MCPEventAction.cc
/// \brief Implementation of the MCPEventAction class
#include "G4SDManager.hh"
#include "PlatformHit.hh"
#include "MCPEventAction.hh"
#include "MCPRunAction.hh"
#include "MCPHistoManager.hh"
#include "MCPProcessManager.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"

#include "MCPAnalysis.hh"
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4int MCPEventAction::event_count = 0;
MCPEventAction::MCPEventAction()
: G4UserEventAction()
{
    fProcessManager = MCPProcessManager::GetProcessManager();
} 

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPEventAction::~MCPEventAction()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPEventAction::BeginOfEventAction(const G4Event*)
{
    fProcessManager->BeginOfEventAction();
	G4cout << "penghuaxing Begin Of Event Action || number is: " << event_count << G4endl;

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPEventAction::EndOfEventAction(const G4Event* event)
{
    fProcessManager->EndOfEventAction();
	auto hcofevent = event->GetHCofThisEvent();
	//only one hitcollection
	auto SDman = G4SDManager::GetSDMpointer();;
	auto collectionid = SDman->GetCollectionID("PlatformCollection");
	PlatformHitsCollection*  hc=static_cast<PlatformHitsCollection * >(hcofevent->GetHC(collectionid));
	
	auto analysisManager = G4AnalysisManager::Instance();
	analysisManager->FillNtupleDColumn(0,0,(*hc)[0]->GetKEnergy());
	analysisManager->FillNtupleIColumn(0,1,(*hc)[0]->GetCharge());
	analysisManager->FillNtupleDColumn(0,2,(*hc)[0]->GetPosition().x());
	analysisManager->FillNtupleDColumn(0,3,(*hc)[0]->GetPosition().y());
	analysisManager->FillNtupleDColumn(0,4,(*hc)[0]->GetPosition().z());


	analysisManager->AddNtupleRow();
	G4cout << "penghuaxing End Of Event Action || number is: " << event_count << G4endl;
	event_count++;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
