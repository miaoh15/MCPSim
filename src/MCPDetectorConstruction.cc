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
	G4NistManager* nist = G4NistManager::Instance();
	
	// Target parameters
	//
	G4double MCP_thickness = parameters->m_MCP_thickness;
	G4double MCP_radius = parameters->m_MCP_radius;
	G4double hole_radius = parameters->m_hole_radius;
	G4double hole_length = parameters->m_hole_length;
	G4double hole_rotate = parameters->m_hole_rotate;

	// electrode
	G4double electrode_thickness = parameters->m_electrode_thickness;
	G4double pos_electrode = (electrode_thickness+MCP_thickness)/2.;
	G4double electrode_hole_radius = hole_radius-parameters->m_electrode_thick_in_hole;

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

	G4Material* Al = nist->FindOrBuildMaterial("G4_Al");
	//     
	// World
	//
	G4double world_length = parameters->m_world_length;
	G4double world_radius = parameters->m_world_radius;
	
	G4VSolid* worldS = new G4Tubs("world", 0., world_radius, world_length/2, 0., 2*pi);
		
	worldLV =                         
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

	G4VSolid* MCPTotalS = new G4Tubs("MCPTotal", 0., MCP_radius, MCP_thickness/2.+electrode_thickness, 0., 2*pi);

	G4LogicalVolume* MCPTotalLV = new G4LogicalVolume(MCPTotalS, Galactic, "MCPTotal");

	new G4PVPlacement(0, G4ThreeVector(), MCPTotalLV, "MCPTotal", worldLV, false, 0, checkOverlaps);

	G4VSolid* holeS = new G4Tubs("hole", 0., hole_radius, hole_length/2, 0., 2*pi);

	G4double rotate = CLHEP::pi*hole_rotate/180;
	CLHEP::HepRotationX RotX_plus = CLHEP::HepRotationX(rotate);
	G4RotationMatrix* Rot_plus  = new G4RotationMatrix(RotX_plus);

	G4VSolid* MCPS_pre = new G4Tubs("MCP_pre", 0., MCP_radius, MCP_thickness/2, 0., 2*pi);

	G4SubtractionSolid* MCPS = new G4SubtractionSolid("MCP",MCPS_pre,holeS,Rot_plus,G4ThreeVector(0,0,0));

	G4LogicalVolume* MCPLV =                         
		new G4LogicalVolume(MCPS,            //its solid
							Silicon_dioxide,             //its material
							"MCP");         //its name*/
				
	new G4PVPlacement(0,                       //no rotation
					G4ThreeVector(),         //at (0,0,0)
					MCPLV,                //its logical volume
					"MCP",              //its name
					MCPTotalLV,              //its mother  volume
					false,                   //no boolean operation
					0,                       //copy number
					checkOverlaps);          //overlaps checking

	// Electrode
	G4VSolid* hole_cut = 
		new G4Tubs("hole_cut", 0., electrode_hole_radius, hole_length/2., 0., 2*pi);
	G4VSolid* electrodeS_pre = 
		new G4Tubs("electrode_pre", 0., MCP_radius, electrode_thickness/2., 0., 2*pi);
	G4VSolid* electrodeS_left = 
		new G4SubtractionSolid("electrode_left",electrodeS_pre, hole_cut, Rot_plus, G4ThreeVector(0.,0.,pos_electrode));
	G4VSolid* electrodeS_right = 
		new G4SubtractionSolid("electrode_right",electrodeS_pre, hole_cut, Rot_plus, G4ThreeVector(0.,0.,-pos_electrode));

	G4LogicalVolume* electrodeLV_left = 
		new G4LogicalVolume(electrodeS_left, Al, "electrode_left");

	new G4PVPlacement(0, 
					G4ThreeVector(0.,0.,-pos_electrode), 
					electrodeLV_left, 
					"electrode", 
					MCPTotalLV, 
					false, 
					0, 
					checkOverlaps);

	G4LogicalVolume* electrodeLV_right = 
		new G4LogicalVolume(electrodeS_right, Al, "electrode_right");

	new G4PVPlacement(0, 
					G4ThreeVector(0.,0.,pos_electrode), 
					electrodeLV_right, 
					"electrode", 
					MCPTotalLV, 
					false, 
					0, 
					checkOverlaps);

	// Visual settings
	G4VisAttributes* MCPTotal_visAttributes = new G4VisAttributes;
	MCPTotal_visAttributes->SetVisibility(false);
	MCPTotal_visAttributes->SetColor(0.,1.,1., 0.3);
	MCPTotalLV->SetVisAttributes(MCPTotal_visAttributes);

	G4VisAttributes* MCP_visAttributes = new G4VisAttributes;
	MCP_visAttributes->SetVisibility(true);
	MCP_visAttributes->SetColor(1., 1., 0., 0.2);
	MCPLV->SetVisAttributes(MCP_visAttributes);

	G4VisAttributes* ele_visAttributes = new G4VisAttributes;
	ele_visAttributes->SetVisibility(true);
	ele_visAttributes->SetColor(1., 0., 0., 0.3);
	electrodeLV_left->SetVisAttributes(ele_visAttributes);
	electrodeLV_right->SetVisAttributes(ele_visAttributes);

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
	worldLV->SetFieldManager(localFieldMgr, true);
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
