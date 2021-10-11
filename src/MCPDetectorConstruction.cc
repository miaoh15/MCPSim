/// \file MCPDetectorConstruction.cc
/// \brief Implementation of the MCPDetectorConstruction class

#include "MCPDetectorConstruction.hh"
#include "MCPParameters.hh"

#include "G4RunManager.hh"
#include "G4NistManager.hh"
#include "G4Trd.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4Tubs.hh"
#include "G4Box.hh"
#include "G4Sphere.hh"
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

#include "PlatformSD.hh"
static const double     Pi  = 3.14159265358979323846;

using namespace CLHEP;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPDetectorConstruction::MCPDetectorConstruction()
: G4VUserDetectorConstruction(),fcheckOverlaps(true),detectorLV(0)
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

G4VPhysicalVolume * MCPDetectorConstruction::Construct()
{
	DefineMaterials();
	return DefineVolumes();
}

void MCPDetectorConstruction::DefineMaterials()
{
	G4String name,symbol;
	G4double a;  // mass of a mole;
	G4double z;  // z=mean number of protons;  

	G4Element* O = new G4Element(name="Oxygen",symbol="O",z=8., a=16.00*g/mole);
	G4Element* Si = new G4Element(name="Silicon",symbol="Si",z=14.,a=28.09*g/mole);

	G4double density; 

	// Vacuum
	new G4Material("Galactic", z=1., a=1.01*g/mole,density= CLHEP::universe_mean_density,
                  kStateGas, 2.73*kelvin, 3.e-18*pascal);
	//SiO2 secondary material
	G4Material* Silicon_dioxide = new G4Material("Emmision_Material", density=2.2*g/cm3, 2);
	Silicon_dioxide->AddElement(Si, 1);
	Silicon_dioxide->AddElement(O, 2);
}

G4VPhysicalVolume * MCPDetectorConstruction::DefineVolumes()
{
	G4Material * vacuum = G4Material::GetMaterial("Galactic");
	G4Material * secondary_material = G4Material::GetMaterial("Emmision_Material");
	G4double world_size = 10*cm;
	//world
	G4VSolid * worldS = new G4Box("world",world_size/2,world_size/2,world_size/2);
	G4LogicalVolume * worldLV = 
		new G4LogicalVolume(worldS,
							vacuum,
							"world"
							);
	G4VPhysicalVolume* worldPV = 
		new G4PVPlacement(0,                     //no rotation
			              G4ThreeVector(),       //at (0,0,0)
				          worldLV,				 //its logical volume
					      "World",               //its name
						  0,                     //its mother  volume
					      false,                 //no boolean operation
						  0,                     //copy number
						  fcheckOverlaps);       //overlaps checking
	//secondary electron emission sample
	G4double R_sample = 3*cm;
	G4double thinkness_sample = 1*cm;

	G4VSolid* sampleS = new G4Tubs("sample", 0., R_sample, thinkness_sample/2, 0., 2*Pi);
	G4LogicalVolume* sampleLV=                         
	new G4LogicalVolume(sampleS,					//its solid
						secondary_material,         //its material
						"sample");					//its name
			   
	new G4PVPlacement(0,											//no rotation
					G4ThreeVector(0,0,-thinkness_sample/2),         //at (0,0,0)
					sampleLV,										//its logical volume
					"sample",										//its name
					worldLV,										//its mother  volume
					false,											//no boolean operation
					0,												//copy number
					fcheckOverlaps);								//overlaps checking
	//platform detector
	G4double r_inner = 2*cm;
	G4double r_outer = 2.2*cm;
	G4VSolid * detectorS = new G4Sphere("detector",r_inner,r_outer,0,2*Pi,0,Pi/2.0);
	detectorLV = 
	new G4LogicalVolume(
						detectorS,
						vacuum,
						"detector"
						);
	new G4PVPlacement(0,											//no rotation
					G4ThreeVector(0,0,0),         //at (0,0,0)
					detectorLV,							            //its logical volume
					"detector",										//its name
					worldLV,										//its mother  volume
					false,											//no boolean operation
					0,												//copy number
					fcheckOverlaps);								//overlaps checking
	//set vis attribute
		
	G4VisAttributes* sampleAttribute = new G4VisAttributes;
	sampleAttribute->SetVisibility(true);
	sampleAttribute->SetColor(1., 1., 0., 0.5);
	sampleLV->SetVisAttributes(sampleAttribute);

	G4VisAttributes* detectorAttribute = new G4VisAttributes;
	detectorAttribute->SetVisibility(true);
	detectorAttribute->SetColor(0.2, 0.8, 0., 0.2);
	detectorLV->SetVisAttributes(detectorAttribute);

	G4VisAttributes * worldAttribute = new G4VisAttributes;
	worldAttribute->SetVisibility(false);
	worldLV->SetVisAttributes(worldAttribute);

	return worldPV;

}

G4LogicalVolume * MCPDetectorConstruction::GetPlatformDetector() const
{
	return detectorLV;
}
void MCPDetectorConstruction::ConstructSDandField()
{
	auto platformSD = new PlatformSD("mySD","PlatformCollection");
	G4SDManager::GetSDMpointer()->AddNewDetector(platformSD);
	SetSensitiveDetector(detectorLV,platformSD);
}


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
