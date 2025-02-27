//
/// \file DetectorMessenger.cc
/// \brief Implementation of the DetectorMessenger class

#include "MCPDetectorMessenger.hh"
#include "MCPDetectorConstruction.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"

#include "MCPGeoBaseMessenger.hh"
#include "MCPGeoListManager.hh"

#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"
#include "MCPDetectorConstruction.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPDetectorMessenger::MCPDetectorMessenger(
                           MCPDetectorConstruction* detectorConstruction)
   : G4UImessenger(),
   fDetectorConstruction(detectorConstruction),
   fDirectory(0),
   fSetMethodCmd(0)
{ 
  fListManager = MCPGeoListManager::GetInstance();
  fDirectory = new G4UIdirectory("/placement/");
  fDirectory->SetGuidance("Transform example detector control");

  pWorldInitilizeCmd = new G4UIcmdWithAString("/MCPGeo/world/initialize",this);
  pUpdateGeoCmd = new G4UIcmdWithAString("/MCPGeo/update",this);
}


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPDetectorMessenger::~MCPDetectorMessenger()
{
  delete fDirectory;
  delete fSetMethodCmd;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPDetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{ 
  if (command == pWorldInitilizeCmd)
  {
    if (newValue == "Box")
    {
      auto man = G4NistManager::Instance();
      sl = new G4Box("world", 1*m, 1*m, 1*m);
      lv = new G4LogicalVolume(sl, man->FindOrBuildMaterial("G4_AIR"), "world");
      pv = new G4PVPlacement(0, G4ThreeVector(), lv,"world",0, false, 0, true);
      fListManager->InsertAGeometry("world", "0");
      fListManager->InsertSolid(sl);
      fListManager->InsertLogical(lv);
      fListManager->InsertPlacement(pv);
      fListManager->InsertMessenger(new MCPBoxMessenger("world", fListManager));
      std::cout << "Box created" << std::endl;
      fListManager->VerboseGeometryList();
      fListManager->VerboseMessengerList();
      fListManager->VerboseSolidList();
    }
  }
  if (command == pUpdateGeoCmd)
  {
    fDetectorConstruction->UpdateGeometry();
  }

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
