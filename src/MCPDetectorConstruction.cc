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
#include "G4Box.hh"
#include "G4Torus.hh"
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

#include "MCPCurveElectricField.hh"

#include "TestGeo.hh"
#include "MCPFieldSetup.hh"

#include "G4GeometryManager.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"
#include "G4ReflectionFactory.hh"

#include "PMTGeo.hh"
#include "MCPGeoListManager.hh"

#include "MCPDetectorMessenger.hh"
using namespace CLHEP;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPDetectorConstruction::MCPDetectorConstruction()
: G4VUserDetectorConstruction()
{ 
	parameters = MCPParameters::GetParameters();
    
	AxisDirection = G4ThreeVector(0.,0.,parameters->m_MCP_thickness);
	AxisDirection.rotateX(-CLHEP::pi*parameters->m_hole_rotate/180);
	if(parameters->Verbose >= 1) cout<<"AxisDirection: "<<AxisDirection.y()<<","<<AxisDirection.z()<<endl;

    NeedReConstruct = false;
    geo_manager = MCPGeoListManager::GetInstance();
    fmessenger = new MCPDetectorMessenger(this);
    

    std::cout << "Penghuaxing Detector Construction is called" << std::endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPDetectorConstruction::~MCPDetectorConstruction()
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......


G4VPhysicalVolume* MCPDetectorConstruction::Construct()
{
  G4NistManager* nist = G4NistManager::Instance();
  G4Material* material = nist->FindOrBuildMaterial("G4_AIR");
    G4GeometryManager::GetInstance()->OpenGeometry();

    // G4PhysicalVolumeStore::GetInstance()->Clean();
    // G4LogicalVolumeStore::GetInstance()->Clean();
    // G4SolidStore::GetInstance()->Clean();
    // G4ReflectionFactory::Instance()->Clean();
    // Clean old geometry, if any
    //

    // pmt = new PMTGeo();
    // return pmt->GetWorldPL();
    if (NeedReConstruct)
    {
        std::cout << "Re construction process!!!!!!!!!" << std::endl;
        geo_manager->VerboseGeometryList();
        geo_manager->VerbosePhysicalList();
        geo_manager->VerboseLogicalList();

        // std::cout << "Re construction detector" << std::endl;
        // pmt = new PMTGeo();
        // return pmt->GetWorldPL();
        return geo_manager->GetPlacement("world");
        G4GeometryManager::GetInstance()->CloseGeometry();
    }
    else
    {
        // pmt = new PMTGeo();
        // return pmt->GetWorldPL();
        det = new TestGeo();
        return det->GetWorldPL();
        G4GeometryManager::GetInstance()->CloseGeometry();
    }
}

void MCPDetectorConstruction::ConstructSDandField(){
    /*
    //**************************************************
    // print some information about parameters
    //**************************************************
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

	if(parameters->m_ElectricField)
    {
        G4double electric = parameters->m_Strength;
        G4double EleFieldValue = (200*volt)/(2*mm);
        G4ElectricField* eleField1 = nullptr;
        G4ElectricField* eleField2 = nullptr;
        G4ElectricField* eleField3 = nullptr;
        G4ElectricField* eleField4 = nullptr;
        G4ElectricField* eleField = nullptr;
        //**************************************************
        // Set electric field
        //**************************************************
        if(parameters->m_FieldType == "Uniform")
        {
            if(parameters->m_SpaceCharge == false) 
            {
            // eleField = new G4UniformElectricField(G4ThreeVector(0, electric*sin(CLHEP::pi*parameters->m_hole_rotate/180), -electric*cos(CLHEP::pi*parameters->m_hole_rotate/180)));
                eleField1 = new G4UniformElectricField(G4ThreeVector(0, EleFieldValue, 0)); 
                eleField2 = new G4UniformElectricField(G4ThreeVector(0, 0, EleFieldValue));
                eleField3 = new G4UniformElectricField(G4ThreeVector(0, -EleFieldValue, 0));
                eleField4 = new G4UniformElectricField(G4ThreeVector(0, 0, EleFieldValue));
            }

            else eleField = new MCPConstantField();
        }
        else if(parameters->m_FieldType == "Curve")
        {
            G4double torus_center = sqrt(parameters->m_pRtor*parameters->m_pRtor - parameters->m_MCP_thickness*parameters->m_MCP_thickness/4.0);
            eleField = new MCPCurveElectricField(G4ThreeVector(torus_center, 0, 0));
        }
        else
        {
            eleField = new MCPElectricField(parameters->m_FieldMap);
        }
        //**************************************************
        // debug electric field
        //**************************************************
        // fstream debug_field;
        // debug_field.open("debug_field.txt", ios::out);
        // int PointNum = 50;
        // G4double x_point, z_point;
        // for (int i = 0; i< PointNum; i++)
        // {
        //     z_point = - parameters->m_MCP_thickness / 2 + i * parameters->m_MCP_thickness / PointNum;
        //     x_point = -sqrt(parameters->m_pRtor*parameters->m_pRtor-z_point*z_point) + parameters->m_torus_center_x;
        //     double point[4] = {x_point, 0, z_point, 0};
        //     double Field[6] = {0,0,0,0,0,0};
        //     eleField->GetFieldValue(point, Field);
        //     debug_field << point[0] << "\t" << point[1] << "\t" << point[2] << "\t";
        //     debug_field << "\t" << Field[3] << "\t" << Field[4] << "\t" << Field[5] << endl;
        // }
        // debug_field.close();


        //G4FieldManager* globalFieldMgr = G4TransportationManager::GetTransportationManager()->GetFieldManager();
        // G4FieldManager* localFieldMgr = new G4FieldManager(eleField);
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
        

        // worldLV->SetFieldManager(localFieldMgr, true);
        //G4ClassicalRK4* fStepper = new G4ClassicalRK4(fEquation, 8);
        //globalFieldMgr->SetDetectorField(eleField);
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
        //auto fIntgrDriver = new G4IntegrationDriver<G4ClassicalRK4>(1e-4*mm, fStepper, 8);
        //globalFieldMgr->SetChordFinder(fChordFinder);

        //globalFieldMgr->GetChordFinder()->SetDeltaChord(1e-7*mm);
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
    */
//    pmt->ConstructSDandField();
}

void MCPDetectorConstruction::UpdateGeometry(MCPGeoListManager* new_geo)
{
    NeedReConstruct = true;
    G4RunManager::GetRunManager()->GeometryHasBeenModified();
    G4RunManager::GetRunManager()->ReinitializeGeometry();
    G4RunManager::GetRunManager()->DefineWorldVolume(Construct());
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
