/// \file MCPDetectorConstruction.hh
/// \brief Definition of the MCPDetectorConstruction class

#ifndef MCPDetectorConstruction_h
#define MCPDetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "G4ThreeVector.hh"
#include "globals.hh"

class G4VPhysicalVolume;
class G4LogicalVolume;
class G4MagInt_Driver;
class G4ChordFinder;
class MCPParameters;
class TestGeo;

/// Detector construction class to define materials and geometry.

class MCPDetectorConstruction : public G4VUserDetectorConstruction
{
	public:
		MCPDetectorConstruction();
		virtual ~MCPDetectorConstruction();

		virtual G4VPhysicalVolume* Construct();
		virtual void ConstructSDandField();
		G4ThreeVector AxisDirection;
	
	private:
		MCPParameters* parameters;

		G4LogicalVolume* worldLV;
		G4LogicalVolume* detectorLV;
		G4LogicalVolume* ele_field_boxLV1;
		G4LogicalVolume* ele_field_boxLV2;
		G4LogicalVolume* ele_field_boxLV3;
		G4LogicalVolume* ele_field_boxLV4;
		TestGeo*  det;


};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif

