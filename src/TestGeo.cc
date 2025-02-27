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
#include "TestGeo.hh"
#include "G4MaterialTable.hh"
#include "G4NistManager.hh"
#include "G4VPVParameterisation.hh"
#include "G4PVPlacement.hh"

#include "MCPGeoListManager.hh"

TestGeo::TestGeo():worldLV(nullptr), worldPL(nullptr)
{
    logicalVolumesList.clear();
    materialsList.clear();
    ConstructMaterials();
    auto worldSL = new G4Box("defaultworld", 10*m, 10*m, 10*m);
    worldLV = new G4LogicalVolume(worldSL, GetMaterial("G4_Galactic"), "defaultworld");
    worldPL = new G4PVPlacement(0, G4ThreeVector(), worldLV, "defaultworld", 0, false, 0, true);
    // geoListManager = MCPGeoListManager::GetInstance();
    // geoListManager->InsertAGeometry("world", "0");
    // geoListManager->InsertSolid(worldSL);
    // geoListManager->InsertLogical(worldLV);
    // geoListManager->InsertPhysical(worldPL);

    ConstructDetector();
}

TestGeo::~TestGeo()
{
    delete worldPL;
    delete worldLV;
}
void TestGeo::ConstructMaterials()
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

void TestGeo::ConstructDetector()
{
    // auto geo1 = new G4Tubs("geo1", 0, 2*m, 1*m, 0, CLHEP::twopi);
    // auto geo1LV = new G4LogicalVolume(geo1, GetMaterial("G4_Galactic"), "geo1");
    // auto geo1PV = new G4PVPlacement(0, G4ThreeVector(0,0, -2*m), geo1LV, "geo1", worldLV, false, 0, true);

    // auto geo2 = new G4Sphere("geo2", 0, 2*m, 0, CLHEP::twopi, 0, CLHEP::pi);
    // auto geo2LV = new G4LogicalVolume(geo2, GetMaterial("G4_AIR"), "geo2");
    // auto geo2PV = new G4PVPlacement(0, G4ThreeVector(0, 0, 2*m), geo2LV, "geo2", worldLV, false, 0, true);
    // logicalVolumesList.push_back(geo1LV);
    // logicalVolumesList.push_back(geo2LV);

}   

G4LogicalVolume* TestGeo::GetWorldLV() const
{
    return worldLV;
}

G4LogicalVolume* TestGeo::GetDetectorLV(std::string name) const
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

G4Material* TestGeo::GetMaterial(std::string name) const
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
