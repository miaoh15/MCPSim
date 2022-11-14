/// \file MCPDetectorConstruction.cc
/// \brief Implementation of the MCPDetectorConstruction class

#include "MCPDetectorConstruction.hh"
#include "MCPParameters.hh"
#include "MCPElectricField.hh"
#include "MCPConstantField.hh"
#include "MCPReadout.hh"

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
#include "G4SDManager.hh"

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
#include "G4StateManager.hh"
#include "G4SystemOfUnits.hh"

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

    // Set curve MCP parameters;
    // Diameter: 10 um;
    // Length Diameter ratio 100: 1;
    // Body resistant is 200 M Omega;
    // Create needed material
    // Get nist material manager
    G4NistManager* nist = G4NistManager::Instance();
    G4Material* Al = nist->FindOrBuildMaterial("G4_Al");

    G4String name,symbol;
    G4double a;  // mass of a mole;
    G4double z;  // z=mean number of protons;
    G4double density;

    G4Element* O = new G4Element(name="Oxygen",symbol="O",z=8., a=16.00*g/mole);
    G4Element* Si = new G4Element(name="Silicon",symbol="Si",z=14.,a=28.09*g/mole);
    G4Material* Galactic = new G4Material("Galactic", z=1., a=1.01*g/mole,density= CLHEP::universe_mean_density,
                                          kStateGas, 2.73*kelvin, 3.e-18*pascal);

    G4Material* Silicon_dioxide = new G4Material("Emmision_Material", density=2.2*g/cm3, 2);
    Silicon_dioxide->AddElement(Si, 1);
    Silicon_dioxide->AddElement(O, 2);




	if (parameters->MessengerVerbose)
	{
		G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
		G4cout << "Enter Detector construct function" << G4endl;
		G4cout << "debug thickness: " << parameters->m_MCP_thickness << "mm" << G4endl;
		G4cout << "debug Voltage: " << parameters->m_Voltage/volt << "V" <<G4endl;
		G4cout << "Max track: " << parameters->m_MaxTracks << G4endl;
		G4cout << "debug zoom: " << parameters->m_zoom_in << G4endl;
		auto state = G4StateManager::GetStateManager();
		G4cout << "state: " << state->GetCurrentState() << G4endl;
		G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
	}

	// Target parameters
	//
	G4double MCP_thickness = parameters->m_MCP_thickness;
	G4double MCP_radius = parameters->m_MCP_radius;
	G4double hole_radius = parameters->m_hole_radius;
	G4double hole_length = 1.5*parameters->m_MCP_thickness;
	G4double hole_rotate = parameters->m_hole_rotate;

	G4double angle_hole = parameters->m_angle_hole*pi/180.;
	G4double distance_hole = parameters->m_distance_hole;

	// electrode
	G4double electrode_thickness = parameters->m_electrode_thickness;
	G4double pos_electrode = (electrode_thickness+MCP_thickness)/2.;
	G4double electrode_hole_radius = hole_radius-parameters->m_electrode_thick_in_hole;
	G4double electrode_depth_in_hole = parameters->m_electrode_depth_in_hole;

	G4double MCPTotal_thickness = 2.*electrode_thickness+MCP_thickness;


	// Option to switch on/off checking of volumes overlaps
	//
	G4bool checkOverlaps = true;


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
	// Test model
	//
	if(parameters->m_model_for_dev){
		G4VSolid* MCPTotalS = new G4Tubs("MCPTotal", 0., MCP_radius, parameters->m_detector_thick/2., 0., 2*pi);

		G4LogicalVolume* MCPTotalLV = new G4LogicalVolume(MCPTotalS, Silicon_dioxide, "MCPTotal");

		new G4PVPlacement(0, G4ThreeVector(), MCPTotalLV, "MCPTotal", worldLV, false, 0, checkOverlaps);

		return worldPV;
	}

	//     
	// MCP
	//

	G4VSolid* MCPTotalS = new G4Tubs("MCPTotal", 0., MCP_radius, MCPTotal_thickness/2., 0., 2*pi);

	G4LogicalVolume* MCPTotalLV = new G4LogicalVolume(MCPTotalS, Galactic, "MCPTotal");

	new G4PVPlacement(0, G4ThreeVector(), MCPTotalLV, "MCPTotal", worldLV, false, 0, checkOverlaps);

	G4VSolid* holeS = new G4Tubs("hole", 0., hole_radius, hole_length/2, 0., 2*pi);

	G4double rotate = CLHEP::pi*hole_rotate/180;
	CLHEP::HepRotationX RotX_plus = CLHEP::HepRotationX(rotate);
	G4RotationMatrix* Rot_plus = new G4RotationMatrix(RotX_plus);
	CLHEP::HepRotationX RotX_minus = CLHEP::HepRotationX(-rotate);
	G4RotationMatrix* Rot_minus = new G4RotationMatrix(RotX_minus);

	G4VSolid* MCPS_pre = new G4Tubs("MCP_pre", 0., MCP_radius, MCP_thickness/2, 0., 2*pi);

	G4SubtractionSolid* MCPS = new G4SubtractionSolid("MCP",MCPS_pre,holeS,Rot_plus,G4ThreeVector(0,0,0));

	for(int i=0; i<6; i++){
		G4double angle = i*angle_hole;
		G4SubtractionSolid* MCP_subtraction = new G4SubtractionSolid("MCP_subtraction", 
			MCPS, holeS, Rot_plus, G4ThreeVector(distance_hole*std::cos(angle), distance_hole*std::sin(angle), 0.));
		MCPS = MCP_subtraction;
	}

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

	//
	// Electrode in surface
	//
	G4VSolid* hole_cut = 
		new G4Tubs("hole_cut", 0., electrode_hole_radius, hole_length/2., 0., 2*pi);
	G4VSolid* electrodeS_pre = 
		new G4Tubs("electrode_pre", 0., MCP_radius, electrode_thickness/2., 0., 2*pi);
	G4VSolid* electrodeS_left = 
		new G4SubtractionSolid("electrode_left",electrodeS_pre, hole_cut, Rot_plus, G4ThreeVector(0.,0.,pos_electrode));
	for(int i=0; i<6; i++){
		G4double angle = i*angle_hole;
		G4SubtractionSolid* electrode_left_subtraction = new G4SubtractionSolid("electrode_left_subtraction", 
			electrodeS_left, hole_cut, Rot_plus, 
			G4ThreeVector(distance_hole*std::cos(angle), distance_hole*std::sin(angle), pos_electrode));
		electrodeS_left = electrode_left_subtraction;
	}

	G4VSolid* electrodeS_right = 
		new G4SubtractionSolid("electrode_right",electrodeS_pre, hole_cut, Rot_plus, G4ThreeVector(0.,0.,-pos_electrode));
	for(int i=0; i<6; i++){
		G4double angle = i*angle_hole;
		G4SubtractionSolid* electrode_right_subtraction = new G4SubtractionSolid("electrode_right_subtraction", 
			electrodeS_right, hole_cut, Rot_plus, 
			G4ThreeVector(distance_hole*std::cos(angle), distance_hole*std::sin(angle), -pos_electrode));
		electrodeS_right = electrode_right_subtraction;
	}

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

	//
	// Electrode in hole
	//
	G4double distance_to_sur = (MCPTotal_thickness-electrode_thickness)/std::cos(rotate);

	G4VSolid* electrodeS_hole1 = new G4SubtractionSolid("electrode_hole1", 
		holeS, MCPTotalS, Rot_minus, G4ThreeVector(0.,0.,-distance_to_sur));
	G4VSolid* electrodeS_hole2 = new G4SubtractionSolid("electrode_hole2", 
		electrodeS_hole1, MCPTotalS, Rot_minus, G4ThreeVector(0.,0.,distance_to_sur));
	G4VSolid* MCP_cut = new G4Tubs("MCP_cut", 
		0., MCP_radius, MCPTotal_thickness/2.-electrode_thickness-electrode_depth_in_hole, 0., 2*pi);
	G4VSolid* electrodeS_hole3 = new G4SubtractionSolid("electrode_hole3", 
		electrodeS_hole2, MCP_cut, Rot_minus, G4ThreeVector());
	G4VSolid* electrodeS_hole = new G4SubtractionSolid("electrode_hole", 
		electrodeS_hole3, hole_cut, 0, G4ThreeVector());

	G4LogicalVolume* electrodeLV_hole = new G4LogicalVolume(electrodeS_hole, Al, "electrode_hole");

	new G4PVPlacement(Rot_plus,
					G4ThreeVector(),
					electrodeLV_hole,
					"electrode_hole",
					MCPTotalLV,
					false,
					0,
					checkOverlaps);

	for(int i=0; i<6; i++){
		G4double angle = i*angle_hole;
		new G4PVPlacement(Rot_plus,
						G4ThreeVector(distance_hole*std::cos(angle), distance_hole*std::sin(angle), 0.),
						electrodeLV_hole,
						"electrode_hole",
						MCPTotalLV,
						false,
						0,
						checkOverlaps);
	}

	G4double detector_thick = parameters->m_detector_thick;
	G4VSolid* detectorS = new G4Tubs("detector",0., MCP_radius, detector_thick/2., 0., 2*pi);
	detectorLV = new G4LogicalVolume(detectorS, Al, "detector");
	new G4PVPlacement(0,
					G4ThreeVector(0., 0., (MCPTotal_thickness+detector_thick)/2.),
					detectorLV,
					"detector",
					worldLV,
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
	ele_visAttributes->SetColor(0.5, 1., 0., 0.3);
	electrodeLV_left->SetVisAttributes(ele_visAttributes);
	electrodeLV_right->SetVisAttributes(ele_visAttributes);
	electrodeLV_hole->SetVisAttributes(ele_visAttributes);

	return worldPV;
}

void MCPDetectorConstruction::ConstructSDandField(){
	if (parameters->MessengerVerbose)
	{
		G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
		G4cout << "Enter SD and Field" << G4endl;
		G4cout << "debug Strength: " << parameters->m_Strength / (volt/m) << "V/m" << G4endl;
		G4cout << "debug SpaceCharge: "<< parameters->m_SpaceCharge << G4endl;
		auto state = G4StateManager::GetStateManager();
		G4cout << "state: " << state->GetCurrentState() << G4endl;
		G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
	}
	if(parameters->m_model_for_dev) return;

	MCPReadout* readout = new MCPReadout("MCPDet/readout");
	SetSensitiveDetector(detectorLV, readout);
	G4SDManager::GetSDMpointer()->AddNewDetector(readout);

	if(parameters->m_ElectricField){

	G4double electric = parameters->m_Strength;
	G4ElectricField* eleField;
	if(parameters->m_FieldType == "Uniform"){
        //
		if(parameters->m_SpaceCharge == false) eleField = new G4UniformElectricField(G4ThreeVector(0,
                                                                                                             electric*sin(CLHEP::pi*parameters->m_hole_rotate/180),
                                                                                                                -electric*cos(CLHEP::pi*parameters->m_hole_rotate/180)));
		else eleField = new MCPConstantField();
	}
	else eleField = new MCPElectricField(parameters->m_FieldMap);
    fstream debug_field;
    debug_field.open("debug_field.txt", ios::out);
    int PointNum = 100;
    for (int i = 0; i< PointNum; i++)
    {
        double Z_position =  (-parameters->m_MCP_thickness/2.0 + i*(parameters->m_MCP_thickness/PointNum));
        debug_field << Z_position;
        double point[4] = {0, 0, Z_position, 0};
        double Field[6] = {0,0,0,0,0,0};
        eleField->GetFieldValue(point, Field);
        debug_field << "\t" << TMath::Sqrt( Field[4] * Field[4] + Field[5] * Field[5])/(CLHEP::volt/CLHEP::m) << endl;
    }
    debug_field.close();


	//G4FieldManager* globalFieldMgr = G4TransportationManager::GetTransportationManager()->GetFieldManager();
	G4FieldManager* localFieldMgr = new G4FieldManager(eleField);
	worldLV->SetFieldManager(localFieldMgr, true);
	G4EqMagElectricField* fEquation = new G4EqMagElectricField(eleField);
	G4DormandPrince745* fStepper = new G4DormandPrince745(fEquation, 8);
	//G4ClassicalRK4* fStepper = new G4ClassicalRK4(fEquation, 8);
	//globalFieldMgr->SetDetectorField(eleField);

	auto fIntgrDriver = new G4IntegrationDriver<G4DormandPrince745>(1e-4*mm, fStepper, 8);
	//auto fIntgrDriver = new G4IntegrationDriver<G4ClassicalRK4>(1e-4*mm, fStepper, 8);
	G4ChordFinder* fChordFinder = new G4ChordFinder(fIntgrDriver);
	//globalFieldMgr->SetChordFinder(fChordFinder);
	localFieldMgr->SetChordFinder(fChordFinder);

	//globalFieldMgr->GetChordFinder()->SetDeltaChord(1e-7*mm);
	localFieldMgr->GetChordFinder()->SetDeltaChord(1e-5*mm);
	localFieldMgr->SetDeltaOneStep(1e-4*mm);
	localFieldMgr->SetDeltaIntersection(1e-5*mm);

	}

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
