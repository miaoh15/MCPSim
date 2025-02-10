#ifndef TestGeo_h
#define TestGeo_h 1

#include "G4LogicalVolume.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4SystemOfUnits.hh"
#include "G4Material.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"
#include "G4PVPlacement.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4Ellipsoid.hh"
#include "G4Torus.hh"
#include "G4Sphere.hh"
#include <vector>
#include "G4PVPlacement.hh"



typedef std::vector<G4LogicalVolume*> ListOfLogicalVolumes;
typedef std::vector<G4Material*> ListOfMaterials;


class TestGeo {
    private:
        G4LogicalVolume* worldLV;
        G4PVPlacement * worldPL;
        ListOfLogicalVolumes logicalVolumesList;
        ListOfMaterials materialsList;
        void ConstructMaterials();
        void ConstructDetector();

    public:
        TestGeo();
        ~TestGeo();
        G4LogicalVolume* GetWorldLV() const;
        inline G4PVPlacement* GetWorldPL() const {return worldPL;};
        G4LogicalVolume* GetDetectorLV(std::string name) const;
        G4Material * GetMaterial(std::string name) const;
};


#endif