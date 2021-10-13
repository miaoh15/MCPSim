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
	fParameters = MCPParameters::GetParameters();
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
	
	G4cout << "penghuaxing this hitcollection has " << hc->entries() << " entries" << G4endl;

	auto analysisManager = G4AnalysisManager::Instance();
	//columeid = 0 的数据在PrimaryGenerate中进行Fill
	analysisManager->FillNtupleDColumn(1,0,fParameters->f_primaryE);
	analysisManager->FillNtupleDColumn(1,1,fParameters->f_theta);
	analysisManager->FillNtupleDColumn(1,2,fParameters->f_phi);
	analysisManager->FillNtupleIColumn(1,3,hc->entries());
	analysisManager->AddNtupleRow(1);
	for (std::size_t i = 0;i<hc->entries();i++)
	{
		analysisManager->FillNtupleDColumn(0,0,(*hc)[i]->GetKEnergy());
		analysisManager->FillNtupleIColumn(0,1,(*hc)[i]->GetCharge());
		analysisManager->FillNtupleDColumn(0,2,(*hc)[i]->GetPosition().x());
		analysisManager->FillNtupleDColumn(0,3,(*hc)[i]->GetPosition().y());
		analysisManager->FillNtupleDColumn(0,4,(*hc)[i]->GetPosition().z());
		analysisManager->AddNtupleRow(0);
	}

	

	G4cout << "penghuaxing End Of Event Action || number is: " << event_count << G4endl;
	//G4cout << "penghuaxing this hitcollection has " << hc->entries() << " entries" << G4endl;
	event_count++;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
