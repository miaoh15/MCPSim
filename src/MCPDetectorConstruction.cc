/// \file MCPDetectorConstruction.cc
/// \brief Implementation of the MCPDetectorConstruction class

#include "MCPDetectorConstruction.hh"

#include "G4RunManager.hh"
#include "G4NistManager.hh"
#include "G4Trd.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"

#include "G4ElectricField.hh"
#include "G4UniformElectricField.hh"
#include "G4FieldManager.hh"
#include "G4TransportationManager.hh"
#include "G4MagIntegratorDriver.hh"
#include "G4ChordFinder.hh"
#include "G4MagIntegratorStepper.hh"
#include "G4EqMagElectricField.hh"
#include "G4ClassicalRK4.hh"
#include "G4DormandPrince745.hh"
#include "G4IntegrationDriver.hh"

static const double     Pi  = 3.14159265358979323846;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPDetectorConstruction::MCPDetectorConstruction()
: G4VUserDetectorConstruction()
{ 
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPDetectorConstruction::~MCPDetectorConstruction()
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* MCPDetectorConstruction::Construct()
{  
  // Get nist material manager
  G4NistManager* nist = G4NistManager::Instance();
  
  // Target parameters
  //
  G4double MCP_thickness = 0.38*mm;
  G4double MCP_radius = 3e-2*mm;
  G4double hole_radius = 3e-3*mm;
  G4double hole_length = 1*mm;
  G4double hole_rotate = 6.;

  G4String name,symbol;
  G4double a;  // mass of a mole;
  G4double z;  // z=mean number of protons;  

  G4Element* O = new G4Element(name="Oxygen",symbol="O",z=8., a=16.00*g/mole);
  G4Element* Si = new G4Element(name="Silicon",symbol="Si",z=14.,a=28.09*g/mole);

  // Option to switch on/off checking of volumes overlaps
  //
  G4bool checkOverlaps = true;

  G4double density; 

  // Vacuum
  G4Material* Galactic = new G4Material("Galactic", z=1., a=1.01*g/mole,density= CLHEP::universe_mean_density,
                  kStateGas, 2.73*kelvin, 3.e-18*pascal);

  G4Material* Silicon_dioxide = new G4Material("Emmision_Material", density=2.2*g/cm3, 2);
  Silicon_dioxide->AddElement(Si, 1);
  Silicon_dioxide->AddElement(O, 2);
  //     
  // World
  //
  G4double world_length = 2*mm;
  G4double world_radius = 0.1*m;;
  
  G4VSolid* worldS = new G4Tubs("world", 0., world_radius, world_length/2, 0., 2*Pi);
      
  G4LogicalVolume* worldLV =                         
    new G4LogicalVolume(worldS,          //its solid
                        Galactic,           //its material
                        "World");            //its name
                                   
  G4VPhysicalVolume* worldPV = 
    new G4PVPlacement(0,                     //no rotation
                      G4ThreeVector(),       //at (0,0,0)
                      worldLV,            //its logical volume
                      "World",               //its name
                      0,                     //its mother  volume
                      false,                 //no boolean operation
                      0,                     //copy number
                      checkOverlaps);        //overlaps checking
                     
  //     
  // Target
  //  
  G4VSolid* MCPS_pre = new G4Tubs("MCP", 0., MCP_radius, MCP_thickness/2, 0., 2*Pi);

  G4VSolid* holeS = new G4Tubs("hole", 0., hole_radius, hole_length/2, 0., 2*Pi);

  CLHEP::HepRotationX RotX = CLHEP::HepRotationX(CLHEP::pi*hole_rotate/180);
  G4RotationMatrix* Rot = new G4RotationMatrix(RotX);
  G4ThreeVector trans(0,0,0);
  G4SubtractionSolid* MCPS = new G4SubtractionSolid("MCP", MCPS_pre, holeS, Rot, trans);

  G4LogicalVolume* MCPLV =                         
    new G4LogicalVolume(MCPS,            //its solid
                        Silicon_dioxide,             //its material
                        "MCP");         //its name
               
  new G4PVPlacement(0,                       //no rotation
                    G4ThreeVector(),         //at (0,0,0)
                    MCPLV,                //its logical volume
                    "MCP",              //its name
                    worldLV,              //its mother  volume
                    false,                   //no boolean operation
                    0,                       //copy number
                    checkOverlaps);          //overlaps checking

  //always return the physical World
  //

  return worldPV;
}

void MCPDetectorConstruction::ConstructSDandField(){
  G4double electric = 500/0.38*(volt/mm);
  G4ElectricField* eleField = new G4UniformElectricField(G4ThreeVector(0, electric*sin(CLHEP::pi*6/180), electric*cos(CLHEP::pi*6/180)));

  G4FieldManager* globalFieldMgr = G4TransportationManager::GetTransportationManager()->GetFieldManager();
  G4EqMagElectricField* fEquation = new G4EqMagElectricField(eleField);
  G4DormandPrince745* fStepper = new G4DormandPrince745(fEquation, 8);
  globalFieldMgr->SetDetectorField(eleField);

  auto fIntgrDriver = new G4IntegrationDriver<G4DormandPrince745>(1e-3*mm, fStepper, 8);
  G4ChordFinder* fChordFinder = new G4ChordFinder(fIntgrDriver);
  globalFieldMgr->SetChordFinder(fChordFinder);


}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
