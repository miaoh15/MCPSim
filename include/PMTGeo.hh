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
#ifndef PMTGeo_h
#define PMTGeo_h 1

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


class MCPGeoListManager;
class MCPParameters;

typedef std::vector<G4LogicalVolume*> ListOfLogicalVolumes;
typedef std::vector<G4Material*> ListOfMaterials;


class PMTGeo {
    private:
        G4LogicalVolume* worldLV;
        G4PVPlacement * worldPL;
        ListOfLogicalVolumes logicalVolumesList;
        ListOfMaterials materialsList;
        MCPGeoListManager* geoListManager;
        MCPParameters* f_parameters;

        // PMT geometry volume
        G4LogicalVolume* detectorLV;
        G4LogicalVolume* ele_field_boxLV1;
        G4LogicalVolume* ele_field_boxLV2;
        G4LogicalVolume* ele_field_boxLV3;
        G4LogicalVolume* ele_field_boxLV4;



        void ConstructMaterials();
        void ConstructDetector();

    public:
        PMTGeo();
        ~PMTGeo();
        G4LogicalVolume* GetWorldLV() const;
        G4LogicalVolume* GetDetectorLV(std::string name) const;
        G4Material* GetMaterial(std::string name) const;
        inline G4PVPlacement* GetWorldPL() const {return worldPL;};
        void ConstructSDandField();
};


#endif