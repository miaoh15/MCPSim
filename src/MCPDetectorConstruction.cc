/// \file MCPDetectorConstruction.cc
/// \brief Implementation of the MCPDetectorConstruction class

#include "MCPDetectorConstruction.hh"
#include "MCPParameters.hh"
#include "MCPElectricField.hh"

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

#include "G4VisAttributes.hh"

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

using namespace CLHEP;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPDetectorConstruction::MCPDetectorConstruction()
: G4VUserDetectorConstruction()
{ 
  parameters = MCPParameters::GetParameters();
  AxisDirection = G4ThreeVector(0.,0.,parameters->m_MCP_thickness);
  AxisDirection.rotateX(-CLHEP::pi*parameters->m_hole_rotate/180);
  if(parameters->Verbose >= 1) cout<<"AxisDirection: "<<AxisDirection.y()<<","<<AxisDirection.z()<<endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPDetectorConstruction::~MCPDetectorConstruction()
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* MCPDetectorConstruction::Construct()
{  
  // Get nist material manager
  //G4NistManager* nist = G4NistManager::Instance();
  
  // Target parameters
  //
  G4double MCP_thickness = parameters->m_MCP_thickness;
  G4double MCP_radius = parameters->m_MCP_radius;
  G4double hole_radius = parameters->m_hole_radius;
  G4double hole_length = parameters->m_hole_length;
  G4double hole_rotate = parameters->m_hole_rotate;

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
  G4double world_length = parameters->m_world_length;
  G4double world_radius = parameters->m_world_radius;
  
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
  // MCP
  //  

  G4VSolid* MCPS = new G4Tubs("MCP", 0., MCP_radius, MCP_thickness/2, 0., 2*Pi);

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

  //
  // Hole
  //

  G4double Cut_thickness = (world_length-MCP_thickness)/2;
  G4double rotate = CLHEP::pi*hole_rotate/180;

  G4VSolid* MCP_Cut = new G4Tubs("MCP_Cut", 0., MCP_radius*2, Cut_thickness/2, 0., 2*Pi);

  G4VSolid* holeS_pre = new G4Tubs("hole_pre", 0., hole_radius, hole_length/2, 0., 2*Pi);

  CLHEP::HepRotationX RotX_plus = CLHEP::HepRotationX(rotate);
  CLHEP::HepRotationX RotX_minus  = CLHEP::HepRotationX(-rotate);
  G4RotationMatrix* Rot_minus = new G4RotationMatrix(RotX_minus);
  G4RotationMatrix* Rot_plus  = new G4RotationMatrix(RotX_plus);
  G4SubtractionSolid* holeS_cut1 = new G4SubtractionSolid("hole_cut1", holeS_pre, MCP_Cut, Rot_minus, 
                              G4ThreeVector(0.,0.,((Cut_thickness+MCP_thickness)/2)/cos(rotate)));
  G4SubtractionSolid* holeS = new G4SubtractionSolid("hole", holeS_cut1, MCP_Cut, Rot_minus, 
                              G4ThreeVector(0.,0.,-((Cut_thickness+MCP_thickness)/2)/cos(rotate)));
  
  holeLV =                         
    new G4LogicalVolume(holeS,            //its solid
                        Galactic,             //its material
                        "hole");         //its name  
  
  new G4PVPlacement(Rot_plus,                       //no rotation
                    G4ThreeVector(),         //at (0,0,0)
                    holeLV,                //its logical volume
                    "hole",              //its name
                    MCPLV,              //its mother  volume
                    false,                   //no boolean operation
                    0,                       //copy number
                    checkOverlaps);          //overlaps checking

  //always return the physical World
  //

  G4VisAttributes* MCP_visAttributes = new G4VisAttributes;
  MCP_visAttributes->SetVisibility(true);
  MCP_visAttributes->SetColor(1., 1., 0., 0.5);
  MCPLV->SetVisAttributes(MCP_visAttributes);

  G4VisAttributes* hole_visAttributes = new G4VisAttributes;
  hole_visAttributes->SetVisibility(true);
  hole_visAttributes->SetColor(0.2, 0.8, 0., 0.7);
  holeLV->SetVisAttributes(hole_visAttributes);

  return worldPV;
}

void MCPDetectorConstruction::ConstructSDandField(){

  if(parameters->m_ElectricField){

  G4double electric = parameters->m_Strength;
  G4ElectricField* eleField;
  if(parameters->m_FieldType == "Uniform") eleField = new G4UniformElectricField(G4ThreeVector(0, electric*sin(CLHEP::pi*6/180), -electric*cos(CLHEP::pi*6/180)));
  else eleField = new MCPElectricField(parameters->m_FieldMap);

  //G4FieldManager* globalFieldMgr = G4TransportationManager::GetTransportationManager()->GetFieldManager();
  G4FieldManager* localFieldMgr = new G4FieldManager(eleField);
  holeLV->SetFieldManager(localFieldMgr, true);
  G4EqMagElectricField* fEquation = new G4EqMagElectricField(eleField);
  G4DormandPrince745* fStepper = new G4DormandPrince745(fEquation, 8);
  //globalFieldMgr->SetDetectorField(eleField);

  auto fIntgrDriver = new G4IntegrationDriver<G4DormandPrince745>(1e-3*mm, fStepper, 8);
  G4ChordFinder* fChordFinder = new G4ChordFinder(fIntgrDriver);
  //globalFieldMgr->SetChordFinder(fChordFinder);
  localFieldMgr->SetChordFinder(fChordFinder);

  //globalFieldMgr->GetChordFinder()->SetDeltaChord(1e-7*mm);
  localFieldMgr->GetChordFinder()->SetDeltaChord(1e-7*mm);

  }

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
