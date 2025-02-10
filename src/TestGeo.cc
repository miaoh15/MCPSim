#include "TestGeo.hh"
#include "G4MaterialTable.hh"
#include "G4NistManager.hh"
#include "G4VPVParameterisation.hh"
#include "G4PVPlacement.hh"



TestGeo::TestGeo():worldLV(nullptr), worldPL(nullptr)
{
    logicalVolumesList.clear();
    materialsList.clear();
    ConstructMaterials();
    auto worldSL = new G4Box("world", 10*m, 10*m, 10*m);
    worldLV = new G4LogicalVolume(worldSL, GetMaterial("G4_Galactic"), "world");
    worldPL = new G4PVPlacement(0, G4ThreeVector(), worldLV, "world", 0, false, 0, true);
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
    auto geo1 = new G4Tubs("geo1", 0, 2*m, 1*m, 0, CLHEP::twopi);
    auto geo1LV = new G4LogicalVolume(geo1, GetMaterial("G4_Galactic"), "geo1");
    auto geo1PV = new G4PVPlacement(0, G4ThreeVector(0,0, -2*m), geo1LV, "geo1", worldLV, false, 0, true);

    auto geo2 = new G4Sphere("geo2", 0, 2*m, 0, CLHEP::twopi, 0, CLHEP::pi);
    auto geo2LV = new G4LogicalVolume(geo2, GetMaterial("G4_AIR"), "geo2");
    auto geo2PV = new G4PVPlacement(0, G4ThreeVector(0, 0, 2*m), geo2LV, "geo2", worldLV, false, 0, true);
    logicalVolumesList.push_back(geo1LV);
    logicalVolumesList.push_back(geo2LV);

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
