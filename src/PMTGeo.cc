/* ====================================================================
* This program is free software: you can redistribute it and/or modify 
* it under the terms of the GNU General Public License as published by 
* the Free Software Foundation, either version 3 of the License, or 
* (at your option) any later version.
* 
* This program is distributed in the hope that it will be useful, 
* but WITHOUT ANY WARRANTY; without even the implied warranty of 
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the 
* GNU General Public License for more details.
* 
* You should have received a copy of the GNU General Public License 
* along with this program. If not, see <https://www.gnu.org/licenses/>.
* ======================================================================
* 
* Author: Huaxing Peng
* Email: penghuaxing@ihep.ac.cn
* Author: Han Miao
* Email: miaohan@ihep.ac.cn
*/ 
#include "PMTGeo.hh"
#include "G4MaterialTable.hh"
#include "G4NistManager.hh"
#include "G4VPVParameterisation.hh"
#include "G4PVPlacement.hh"

#include "MCPGeoListManager.hh"
#include "MCPParameters.hh"
#include "G4StateManager.hh"
#include "G4ElectricField.hh"
#include "G4UniformElectricField.hh"
#include "G4FieldManager.hh"

#include "G4EqMagElectricField.hh"
#include "G4DormandPrince745.hh"
#include "G4IntegrationDriver.hh"
#include "G4ChordFinder.hh"

#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"


PMTGeo::PMTGeo():
    worldLV(nullptr),
    worldPL(nullptr),
    ele_field_boxLV1(nullptr),
    ele_field_boxLV2(nullptr),
    ele_field_boxLV3(nullptr),
    ele_field_boxLV4(nullptr)
{
    logicalVolumesList.clear();
    materialsList.clear();
    ConstructMaterials();
    // auto worldSL = new G4Box("world", 10*m, 10*m, 10*m);
    // worldLV = new G4LogicalVolume(worldSL, GetMaterial("G4_Galactic"), "worldv");
    // worldPL = new G4PVPlacement(0, G4ThreeVector(), worldLV, "world", 0, false, 0, true);
    // geoListManager = new MCPGeoListManager();
    // geoListManager->InsertAGeometry("world", "0");
    // geoListManager->InsertSolid(worldSL);
    // geoListManager->InsertLogical(worldLV);
    // geoListManager->InsertPhysical(worldPL);

    f_parameters = MCPParameters::GetParameters();

    ConstructDetector();
}

PMTGeo::~PMTGeo()
{
    delete worldPL;
    delete worldLV;
}
void PMTGeo::ConstructMaterials()
{
    auto man = G4NistManager::Instance();
    auto air = man->FindOrBuildMaterial("G4_AIR");
    auto vacuum = man->FindOrBuildMaterial("G4_Galactic");
    auto water = man->FindOrBuildMaterial("G4_WATER");
    auto detectorMaterial = man->FindOrBuildMaterial("G4_Al");
    materialsList.push_back(air);
    materialsList.push_back(vacuum);
    materialsList.push_back(water);
    materialsList.push_back(detectorMaterial);
}

void PMTGeo::ConstructDetector()
{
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




	if (f_parameters->MessengerVerbose)
	{
		G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
		G4cout << "Enter Detector construct function" << G4endl;
		G4cout << "debug thickness: " << f_parameters->m_MCP_thickness << "mm" << G4endl;
		G4cout << "debug Voltage: " << f_parameters->m_Voltage/volt << "V" <<G4endl;
		G4cout << "Max track: " << f_parameters->m_MaxTracks << G4endl;
		G4cout << "debug zoom: " << f_parameters->m_zoom_in << G4endl;
		auto state = G4StateManager::GetStateManager();
		G4cout << "state: " << state->GetCurrentState() << G4endl;
		G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
	}
    //**************************************************
	// Target parameters
    //**************************************************
// 	G4double MCP_thickness = parameters->m_MCP_thickness;
// 	G4double MCP_radius = parameters->m_MCP_radius;
// 	G4double hole_radius = parameters->m_hole_radius;
// 	G4double hole_length = 1.5*parameters->m_MCP_thickness;
// 	G4double hole_rotate = parameters->m_hole_rotate;

// 	G4double angle_hole = parameters->m_angle_hole*pi/180.;
// 	G4double distance_hole = parameters->m_distance_hole;

// 	// electrode
// 	G4double electrode_thickness = parameters->m_electrode_thickness;
// 	G4double electrode_hole_radius = hole_radius-parameters->m_electrode_thick_in_hole;
// //	G4double electrode_depth_in_hole = parameters->m_electrode_depth_in_hole;
//     G4double pos_electrode = (electrode_thickness+MCP_thickness)/2.;

// 	G4double MCPTotal_thickness = 2.*(electrode_thickness)+MCP_thickness;

//     //Curve Parameters
//     G4double torus_center = parameters->m_torus_center_x;
//     std::cout << "***************************************************" << std::endl;
//     std::cout << "Torus center: " << torus_center << std::endl;
//     std::cout << "***************************************************" << std::endl;


// 	// Option to switch on/off checking of volumes overlaps
// 	//
	G4bool checkOverlaps = true;


//**************************************************
// World
//**************************************************
// 	G4double world_length = parameters->m_world_length;
// 	G4double world_radius = parameters->m_world_radius;
	
// 	G4VSolid* worldS = new G4Tubs("world", 0., world_radius, world_length/2, 0., 2*pi);
		
// 	worldLV =                         
// 		new G4LogicalVolume(worldS,
// 							Galactic,
// 							"World");
									
// 	G4VPhysicalVolume* worldPV =
//             new G4PVPlacement(0,
//                               G4ThreeVector(),
//                               worldLV,
//                               "World",
//                               0,
//                               false,
//                               0,
//                               checkOverlaps);

//     //**************************************************
//     // curve channel model
//     //**************************************************

//     //**************************************************
//     // MCP Container
//     //**************************************************
// 	G4VSolid* MCPTotalS = new G4Tubs("MCPTotal",
//                                      0.,
//                                      MCP_radius,
//                                      MCPTotal_thickness/2.,
//                                      0.,
//                                      2*pi);
// 	G4LogicalVolume* MCPTotalLV = new G4LogicalVolume(MCPTotalS, Galactic, "MCPTotal");
// 	new G4PVPlacement(0,
//                       G4ThreeVector(),
//                       MCPTotalLV,
//                       "MCPTotal",
//                       worldLV,
//                       false,
//                       0,
//                       checkOverlaps);

//     //**************************************************
//     // Curve Channel
//     //**************************************************
//     G4VSolid * ChannelS = new G4Torus("ChannelS", 0, parameters->m_hole_radius, parameters->m_pRtor, 0, 2*pi);
//     G4VSolid* MCPS_pre = new G4Tubs("MCP_pre", 0., MCP_radius, MCP_thickness/2, 0., 2*pi);

//     // define rotate matrix
//     G4RotationMatrix * rotX = new G4RotationMatrix();
//     rotX->rotateX(pi/2.0);
//     // Position Torus Center is sqrt(Rtor^2 - (MCP_thickness/2)^2)
//     G4SubtractionSolid * CurveMCPS =
//             new G4SubtractionSolid("CurveMCPS",
//                                    MCPS_pre,
//                                    ChannelS,
//                                    rotX,
//                                    G4ThreeVector(torus_center, 0, 0));


// 	for(int i=0; i<6; i++)
//     {
// 		G4double angle = i*angle_hole;
//         CurveMCPS = new G4SubtractionSolid("CurveMCPS",
//                                            CurveMCPS,
//                                            ChannelS,
//                                            rotX,
//                                            G4ThreeVector(torus_center+distance_hole*cos(angle), distance_hole*sin(angle), 0));
// 	}

// 	G4LogicalVolume* CurveMCPL=
//             new G4LogicalVolume(CurveMCPS,
//                                 Silicon_dioxide,
//                                 "MCP");

// 	new G4PVPlacement(0,
//                       G4ThreeVector(),
//                       CurveMCPL,
//                       "MCP",
//                       MCPTotalLV,
//                       false,
//                       0,
//                       checkOverlaps);
// 	//**************************************************
// 	// Electrode in surface
// 	//**************************************************
//     G4VSolid * curve_cut = new G4Torus("curve_cut", 0, parameters->m_hole_radius, parameters->m_pRtor, 0, 2*pi);
// 	G4VSolid * electrodeS_pre =
// 		new G4Tubs("electrode_pre", 0., MCP_radius, (electrode_thickness)/2., 0., 2*pi);
// 	G4VSolid* electrodeS_left =
// 		new G4SubtractionSolid("electrode_left",electrodeS_pre, curve_cut, rotX, G4ThreeVector(torus_center,0.,pos_electrode));
// 	for(int i=0; i<6; i++)
//     {
// 		G4double angle = i*angle_hole;
//         electrodeS_left = new G4SubtractionSolid("electrode_left",
//                                                  electrodeS_left,
//                                                  curve_cut,
//                                                  rotX,
//                                                  G4ThreeVector(torus_center+distance_hole*cos(angle), distance_hole*sin(angle), pos_electrode));
// 	}

// 	G4VSolid* electrodeS_right =
//             new G4SubtractionSolid("electrode_right",electrodeS_pre,curve_cut,rotX, G4ThreeVector(torus_center,0.,-pos_electrode));
// 	for(int i=0; i<6; i++)
//     {
// 		G4double angle = i*angle_hole;
//         electrodeS_right = new G4SubtractionSolid("electrodeS_right",
//                                                   electrodeS_right,
//                                                   curve_cut,
//                                                   rotX,
//                                                   G4ThreeVector(torus_center+distance_hole*cos(angle), distance_hole*sin(angle), -pos_electrode));
// 	}

// 	G4LogicalVolume* electrodeLV_left =
//             new G4LogicalVolume(electrodeS_left, Al, "electrode_left");

// 	new G4PVPlacement(0,
//                       G4ThreeVector(0.,0.,-pos_electrode),
//                       electrodeLV_left,
//                       "electrode",
//                       MCPTotalLV,
//                       false,
//                       0,
//                       checkOverlaps);

// 	G4LogicalVolume* electrodeLV_right =
// 		new G4LogicalVolume(electrodeS_right, Al, "electrode_right");

// 	new G4PVPlacement(0,
// 					G4ThreeVector(0.,0.,pos_electrode),
// 					electrodeLV_right,
// 					"electrode",
// 					MCPTotalLV,
// 					false,
// 					0,
// 					checkOverlaps);


//     //**************************************************
//     // Detector Construction
//     //**************************************************

// 	G4double detector_thick = parameters->m_detector_thick;
// 	G4VSolid* detectorS = new G4Tubs("detector",0., MCP_radius, detector_thick/2., 0., 2*pi);
// 	detectorLV = new G4LogicalVolume(detectorS, Al, "detector");
// 	new G4PVPlacement(0,
//                       G4ThreeVector(0., 0., (MCPTotal_thickness+detector_thick)/2.),
//                       detectorLV,
//                       "detector",
//                       worldLV,
//                       false,
//                       0,
//                       checkOverlaps);

    //**************************************************
    // PMT Geometry parameters
    //**************************************************
    G4double dynode_delte_z = 10 * mm; 
    G4double dynode_R = 10 * mm;
    G4double dynode_width = 15 * mm;
    G4double dynode_seq = 15;
    G4double mesh_par = 1 * mm;
    G4double bound_mesh_par = 20 * mm;
    G4double delta_y = 1 * mm;
    G4double delta_z = 2*delta_y;
    G4double space_bound = 80 * mm;

    // define a box world
    
	G4VSolid* worldS = new G4Box("world", space_bound, space_bound, space_bound);
		
	worldLV =                         
		new G4LogicalVolume(worldS,
							Galactic,
							"World");
									
	worldPL = 
        new G4PVPlacement(0,
                          G4ThreeVector(),
                          worldLV,
                          "World",
                          0,
                          false,
                          0,
                          checkOverlaps);

    // define a detector body

    G4VSolid* detectorS = new G4Tubs("detector", 0, 15*mm, 1*mm/2.0, 0, 2*CLHEP::pi);
    detectorLV = new G4LogicalVolume(detectorS, Al, "detector");
    new G4PVPlacement(
        0, 
        G4ThreeVector(0, 0, -50*mm),
        detectorLV,
        "detector",
        worldLV,
        false,
        0,
        checkOverlaps
    );

    // Define PMT dynode

    G4Tubs * dynodeS = new G4Tubs(
        "dynode",
        dynode_R,
        dynode_R+0.1*mm,
        dynode_width/2.0,
        0, 
        CLHEP::pi/2.0
    );
    G4LogicalVolume * dynodeLV = new G4LogicalVolume(
        dynodeS,
        Silicon_dioxide,
        "dynode"
    );

    G4Tubs * dynode_sideS = new G4Tubs(
        "dynode",
        0,
        dynode_R+0.1*mm,
        0.1*mm/2.0,
        0, 
        CLHEP::pi/2.0
    );
    G4LogicalVolume * dynode_sideLV = new G4LogicalVolume(
        dynode_sideS,
        Silicon_dioxide,
        "dynode_side"
    );

    // Define electron field Box

    G4Box * ele_field_boxS = new G4Box(
        "ele_field1",
        dynode_width/2.0,
        dynode_R/2.0, 
        delta_z/2.0
    );
    ele_field_boxLV1 = new G4LogicalVolume(
        ele_field_boxS,
        Galactic,
        "ele_field1"
    );
    ele_field_boxLV2 = new G4LogicalVolume(
        ele_field_boxS,
        Galactic,
        "ele_field2"
    );
    ele_field_boxLV3 = new G4LogicalVolume(
        ele_field_boxS,
        Galactic,
        "ele_field3"
    );
    ele_field_boxLV4 = new G4LogicalVolume(
        ele_field_boxS,
        Galactic,
        "ele_field4"
    );


    G4int No;
    for(G4int i = 0; i<=dynode_seq; ++i)
    {
        No = (int) i/4;
        if (i%4 == 0)
        {
            G4ThreeVector position(0, delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2);
            G4ThreeVector position_side1(dynode_width/2. + 0.1*mm/2., delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2);
            G4ThreeVector position_side2(-dynode_width/2.-0.1*mm/2., delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2);
            G4ThreeVector ele_position(0, 0, 5*dynode_R-No*(dynode_R+delta_z)*2-dynode_R/2.);
            G4RotationMatrix Rot = G4RotationMatrix();
            G4RotationMatrix eleRot = G4RotationMatrix();
            Rot.rotateY(CLHEP::pi/2.0); 
            eleRot.rotateX(CLHEP::pi/2.);

            G4Transform3D tran = G4Transform3D(Rot, position);
            G4Transform3D tran_side1 = G4Transform3D(Rot, position_side1);
            G4Transform3D tran_side2 = G4Transform3D(Rot, position_side2);
            G4Transform3D tran_ele = G4Transform3D(eleRot, ele_position);
            
            new G4PVPlacement(tran, 
                            dynodeLV, 
                            "stage", 
                            worldLV, 
                            false, 
                            i, 
                            checkOverlaps);
            new G4PVPlacement(tran_side1, 
                            dynode_sideLV, 
                            "stage_side", 
                            worldLV, 
                            false, 
                            i, 
                            checkOverlaps);
            new G4PVPlacement(tran_side2, 
                            dynode_sideLV, 
                            "stage_side", 
                            worldLV, 
                            false, 
                            i + dynode_seq, 
                            checkOverlaps);
            new G4PVPlacement(tran_ele, 
                            ele_field_boxLV1, 
                            "field", 
                            worldLV, 
                            false, 
                            i , 
                            checkOverlaps);
        
        }
        else if (i%4 == 1)
        {
            G4ThreeVector position(0, -delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2-dynode_R);
            G4ThreeVector position_side1((dynode_width+0.1*mm)/2., -delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2-dynode_R);
            G4ThreeVector position_side2(-(dynode_width+0.1*mm)/2., -delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2-dynode_R);
            G4ThreeVector ele_position(0, -delta_y-dynode_R/2.0, 5*dynode_R-No*(dynode_R+delta_z)*2-dynode_R-delta_z/2.0);
            G4RotationMatrix Rot = G4RotationMatrix();
            G4RotationMatrix eleRot = G4RotationMatrix();
            Rot.rotateY(-CLHEP::pi/2.0); 
            Rot.rotateX(CLHEP::pi/2.0);
            G4Transform3D tran = G4Transform3D(Rot, position);
            G4Transform3D tran_side1 = G4Transform3D(Rot, position_side1);
            G4Transform3D tran_side2 = G4Transform3D(Rot, position_side2);
            G4Transform3D tran_ele = G4Transform3D(eleRot, ele_position);
            new G4PVPlacement(tran_ele, 
                            ele_field_boxLV2, 
                            "field", 
                            worldLV, 
                            false, 
                            i , 
                            checkOverlaps);
            new G4PVPlacement(tran_side1, 
                            dynode_sideLV, 
                            "stage_side", 
                            worldLV, 
                            false, 
                            i, 
                            checkOverlaps);
            new G4PVPlacement(tran_side2, 
                            dynode_sideLV, 
                            "stage_side", 
                            worldLV, 
                            false, 
                            i + dynode_seq, 
                            checkOverlaps);
            
            new G4PVPlacement(tran, 
                            dynodeLV, 
                            "stage", 
                            worldLV, 
                            false, 
                            i, 
                            checkOverlaps);

        }
        else if (i%4 == 2)
        {
            G4ThreeVector position(0, -delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2-dynode_R-delta_z);
            G4ThreeVector position_side1((dynode_width+0.1*mm)/2., -delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2-dynode_R-delta_z);
            G4ThreeVector position_side2(-(dynode_width+0.1*mm)/2., -delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2-dynode_R-delta_z);
            G4ThreeVector ele_position(0, 0, 5*dynode_R-No*(dynode_R+delta_z)*2-dynode_R-delta_z-dynode_R/2.0);
            G4RotationMatrix Rot = G4RotationMatrix();
            G4RotationMatrix eleRot = G4RotationMatrix();
            Rot.rotateY(CLHEP::pi/2.0); 
            Rot.rotateX(-CLHEP::pi/2.0);
            eleRot.rotateX(CLHEP::pi/2.0);
            G4Transform3D tran = G4Transform3D(Rot, position);
            G4Transform3D tran_side1 = G4Transform3D(Rot, position_side1);
            G4Transform3D tran_side2 = G4Transform3D(Rot, position_side2);
            G4Transform3D tran_ele = G4Transform3D(eleRot, ele_position);
            new G4PVPlacement(tran_ele, 
                            ele_field_boxLV3, 
                            "field", 
                            worldLV, 
                            false, 
                            i , 
                            checkOverlaps);
            new G4PVPlacement(tran_side1, 
                            dynode_sideLV, 
                            "stage_side", 
                            worldLV, 
                            false, 
                            i, 
                            checkOverlaps);
            new G4PVPlacement(tran_side2, 
                            dynode_sideLV, 
                            "stage_side", 
                            worldLV, 
                            false, 
                            i + dynode_seq, 
                            checkOverlaps);
            
            new G4PVPlacement(tran, 
                            dynodeLV, 
                            "stage", 
                            worldLV, 
                            false, 
                            i, 
                            checkOverlaps);

        }
        else if (i%4 == 3)
        {
            G4ThreeVector position(0, delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2-2*dynode_R-delta_z);
            G4ThreeVector position_side1((dynode_width+0.1*mm)/2., delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2-2*dynode_R-delta_z);
            G4ThreeVector position_side2(-(dynode_width+0.1*mm)/2., delta_y, 5*dynode_R-No*(dynode_R+delta_z)*2-2*dynode_R-delta_z);
            G4ThreeVector ele_position(0, delta_y+dynode_R/2.0, 5*dynode_R-No*(dynode_R+delta_z)*2-2*dynode_R-delta_z-delta_z/2.);
            G4RotationMatrix Rot = G4RotationMatrix();
            G4RotationMatrix eleRot = G4RotationMatrix();
            Rot.rotateY(-CLHEP::pi/2.0); 
            G4Transform3D tran = G4Transform3D(Rot, position);
            G4Transform3D tran_side1 = G4Transform3D(Rot, position_side1);
            G4Transform3D tran_side2 = G4Transform3D(Rot, position_side2);
            G4Transform3D tran_ele = G4Transform3D(eleRot, ele_position);
            new G4PVPlacement(tran_ele, 
                            ele_field_boxLV4, 
                            "field", 
                            worldLV, 
                            false, 
                            i , 
                            checkOverlaps);
            new G4PVPlacement(tran_side1, 
                            dynode_sideLV, 
                            "stage_side", 
                            worldLV, 
                            false, 
                            i, 
                            checkOverlaps);
            new G4PVPlacement(tran_side2, 
                            dynode_sideLV, 
                            "stage_side", 
                            worldLV, 
                            false, 
                            i + dynode_seq, 
                            checkOverlaps);
            
            new G4PVPlacement(tran, 
                            dynodeLV, 
                            "stage", 
                            worldLV, 
                            false, 
                            i, 
                            checkOverlaps);
        
        }
    }




        

    //**************************************************
    // Visual settings
    //**************************************************
	G4VisAttributes* MCPTotal_visAttributes = new G4VisAttributes;
	MCPTotal_visAttributes->SetVisibility(false);
	MCPTotal_visAttributes->SetColor(1.,0.,0., 1);
	// MCPTotalLV->SetVisAttributes(MCPTotal_visAttributes);

	G4VisAttributes* MCP_visAttributes = new G4VisAttributes;
	MCP_visAttributes->SetVisibility(true);
	MCP_visAttributes->SetColor(1., 0., 1., 0.9);
    ele_field_boxLV1->SetVisAttributes(MCP_visAttributes);
    ele_field_boxLV2->SetVisAttributes(MCP_visAttributes);
    ele_field_boxLV3->SetVisAttributes(MCP_visAttributes);
    ele_field_boxLV4->SetVisAttributes(MCP_visAttributes);


	G4VisAttributes* ele_visAttributes = new G4VisAttributes;
	ele_visAttributes->SetVisibility(true);
	ele_visAttributes->SetColor(0.5, 1., 0., 0.3);
    dynodeLV->SetVisAttributes(ele_visAttributes);
	dynode_sideLV->SetVisAttributes(ele_visAttributes);
}   

void PMTGeo::ConstructSDandField()
{
    //**************************************************
    // print some information about parameters
    //**************************************************
	if (f_parameters->MessengerVerbose)
	{
		G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
		G4cout << "Enter SD and Field" << G4endl;
		G4cout << "debug Strength: " << f_parameters->m_Strength / (volt/m) << "V/m" << G4endl;
		G4cout << "debug SpaceCharge: "<< f_parameters->m_SpaceCharge << G4endl;
		auto state = G4StateManager::GetStateManager();
		G4cout << "state: " << state->GetCurrentState() << G4endl;
		G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
	}

    G4double electric = f_parameters->m_Strength;
    G4double EleFieldValue = (200*volt)/(2*mm);
    G4ElectricField* eleField1 = nullptr;
    G4ElectricField* eleField2 = nullptr;
    G4ElectricField* eleField3 = nullptr;
    G4ElectricField* eleField4 = nullptr;
    //**************************************************
    // Set electric field
    //**************************************************
    eleField1 = new G4UniformElectricField(G4ThreeVector(0, EleFieldValue, 0)); 
    eleField2 = new G4UniformElectricField(G4ThreeVector(0, 0, EleFieldValue));
    eleField3 = new G4UniformElectricField(G4ThreeVector(0, -EleFieldValue, 0));
    eleField4 = new G4UniformElectricField(G4ThreeVector(0, 0, EleFieldValue));

    //**************************************************
    // debug electric field
    //**************************************************
    // fstream debug_field;
    // debug_field.open("debug_field.txt", ios::out);
    // int PointNum = 50;
    // G4double x_point, z_point;
    // for (int i = 0; i< PointNum; i++)
    // {
    //     z_point = - f_parameters->m_MCP_thickness / 2 + i * f_parameters->m_MCP_thickness / PointNum;
    //     x_point = -sqrt(f_parameters->m_pRtor*f_parameters->m_pRtor-z_point*z_point) + f_parameters->m_torus_center_x;
    //     double point[4] = {x_point, 0, z_point, 0};
    //     double Field[6] = {0,0,0,0,0,0};
    //     eleField->GetFieldValue(point, Field);
    //     debug_field << point[0] << "\t" << point[1] << "\t" << point[2] << "\t";
    //     debug_field << "\t" << Field[3] << "\t" << Field[4] << "\t" << Field[5] << endl;
    // }
    // debug_field.close();



    G4FieldManager * localFieldMgr1 = new G4FieldManager(eleField1);            
    G4FieldManager * localFieldMgr2 = new G4FieldManager(eleField2);            
    G4FieldManager * localFieldMgr3 = new G4FieldManager(eleField3);            
    G4FieldManager * localFieldMgr4 = new G4FieldManager(eleField4);            
    vector<G4FieldManager*> fieldMgrList;
    fieldMgrList.push_back(localFieldMgr1);
    fieldMgrList.push_back(localFieldMgr2);
    fieldMgrList.push_back(localFieldMgr3);
    fieldMgrList.push_back(localFieldMgr4);

    ele_field_boxLV1->SetFieldManager(fieldMgrList.at(0), true);
    ele_field_boxLV2->SetFieldManager(fieldMgrList.at(1), true);
    ele_field_boxLV3->SetFieldManager(fieldMgrList.at(2), true);
    ele_field_boxLV4->SetFieldManager(fieldMgrList.at(3), true);
    
    G4EqMagElectricField*   fEquation1 = new G4EqMagElectricField(eleField1);
    G4DormandPrince745*     fStepper1 = new G4DormandPrince745(fEquation1, 8);
    auto                    fIntgrDriver1 = new G4IntegrationDriver<G4DormandPrince745>(1e-4*mm, fStepper1, 8);
    G4ChordFinder*          fChordFinder1 = new G4ChordFinder(fIntgrDriver1);

    G4EqMagElectricField*   fEquation2 = new G4EqMagElectricField(eleField2);
    G4DormandPrince745*     fStepper2 = new G4DormandPrince745(fEquation2, 8);
    auto                    fIntgrDriver2 = new G4IntegrationDriver<G4DormandPrince745>(1e-4*mm, fStepper2, 8);
    G4ChordFinder*          fChordFinder2 = new G4ChordFinder(fIntgrDriver2);

    G4EqMagElectricField*   fEquation3 = new G4EqMagElectricField(eleField3);
    G4DormandPrince745*     fStepper3 = new G4DormandPrince745(fEquation3, 8);
    auto                    fIntgrDriver3 = new G4IntegrationDriver<G4DormandPrince745>(1e-4*mm, fStepper3, 8);
    G4ChordFinder*          fChordFinder3 = new G4ChordFinder(fIntgrDriver3);

    G4EqMagElectricField*   fEquation4 = new G4EqMagElectricField(eleField4);
    G4DormandPrince745*     fStepper4 = new G4DormandPrince745(fEquation4, 8);
    auto                    fIntgrDriver4 = new G4IntegrationDriver<G4DormandPrince745>(1e-4*mm, fStepper4, 8);
    G4ChordFinder*          fChordFinder4 = new G4ChordFinder(fIntgrDriver4);


    fieldMgrList.at(0)->SetChordFinder(fChordFinder1);
    fieldMgrList.at(0)->GetChordFinder()->SetDeltaChord(1e-5*mm);
    fieldMgrList.at(0)->SetDeltaOneStep(1e-4*mm);
    fieldMgrList.at(0)->SetDeltaIntersection(1e-5*mm);

    fieldMgrList.at(1)->SetChordFinder(fChordFinder2);
    fieldMgrList.at(1)->GetChordFinder()->SetDeltaChord(1e-5*mm);
    fieldMgrList.at(1)->SetDeltaOneStep(1e-4*mm);
    fieldMgrList.at(1)->SetDeltaIntersection(1e-5*mm);

    fieldMgrList.at(2)->SetChordFinder(fChordFinder3);
    fieldMgrList.at(2)->GetChordFinder()->SetDeltaChord(1e-5*mm);
    fieldMgrList.at(2)->SetDeltaOneStep(1e-4*mm);
    fieldMgrList.at(2)->SetDeltaIntersection(1e-5*mm);

    fieldMgrList.at(3)->SetChordFinder(fChordFinder4);
    fieldMgrList.at(3)->GetChordFinder()->SetDeltaChord(1e-5*mm);
    fieldMgrList.at(3)->SetDeltaOneStep(1e-4*mm);
    fieldMgrList.at(3)->SetDeltaIntersection(1e-5*mm);
}

G4LogicalVolume* PMTGeo::GetWorldLV() const
{
    return worldLV;
}

G4LogicalVolume* PMTGeo::GetDetectorLV(std::string name) const
{
    for(auto lv : logicalVolumesList)
    {
        if(lv->GetName() == name)
        {
            std::cout << "GetDetectorLV: " << name << std::endl;
            return lv;
        }
    }
    throw std::invalid_argument("Detector LV not found");
    return nullptr;
}

G4Material* PMTGeo::GetMaterial(std::string name) const
{
    for(auto mat : materialsList)
    {
        if(mat->GetName() == name)
        {
            std::cout << "GetMaterial: " << name << std::endl;
            return mat;
        }
    }
    throw std::invalid_argument("Material not found");
    return nullptr;
}
