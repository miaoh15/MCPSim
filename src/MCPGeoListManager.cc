#include "MCPGeoListManager.hh"
#include "MCPBoxMessenger.hh"
#include "G4PVPlacement.hh"

MCPGeoListManager* MCPGeoListManager::fGeoManager = nullptr;

MCPGeoListManager::MCPGeoListManager()
{
    std::cout << "In Constructor of MCPGeoListManager::MCPGeoListManager()" << std::endl;
    ClearList();
    // f_box_messenger = new MCPBoxMessenger("world", this);
    std::cout << "Penghuaxing MCPGeoListManager is created" << std::endl;
}

MCPGeoListManager::~MCPGeoListManager()
{
    if (f_box_messenger) {
    delete f_box_messenger;
    }
    // if (f_sphere_messenger) {
    // delete f_sphere_messenger;
    // }
}

G4VSolid* MCPGeoListManager::GetSolid(G4String name)
{
    for (auto it: f_solid_list) {
        if (it->GetName() == name) {
            return it;
        }
    }
    return nullptr;
}

G4LogicalVolume* MCPGeoListManager::GetLogical(G4String name)
{
    for (auto it: f_logical_list) {
        if (it->GetName() == name) {
            return it;
        }
    }
    return nullptr;
}

G4PVPlacement* MCPGeoListManager::GetPlacement(G4String name)
{
    for (auto it: f_placement_list) {
        if (it->GetName() == name) {
            return it;
            std::cout << "Penghuaxing Find the world Physical Volume" << std::endl;
        }
    }
    return nullptr;
}

MCPGeoBaseMessenger* MCPGeoListManager::GetMessenger(G4String name)
{
    for (auto it: f_geo_messenger_list) {
        if(it->GetName() == name){
            return it;
        }
    }
    return nullptr;
}



void MCPGeoListManager::InsertAGeometry(G4String name, G4String mothername)
{
    f_child_and_mother_list.push_back(std::make_pair(name, mothername));
}

void MCPGeoListManager::InsertSolid(G4VSolid* solid)
{
    f_solid_list.push_back(solid);
}

void MCPGeoListManager::InsertLogical(G4LogicalVolume* logical)
{
    f_logical_list.push_back(logical);
}

void MCPGeoListManager::InsertPlacement(G4PVPlacement* place)
{
    f_placement_list.push_back(place);
}

void MCPGeoListManager::InsertMessenger(MCPGeoBaseMessenger* messenger)
{
    f_geo_messenger_list.push_back(messenger);
}


G4String MCPGeoListManager::SeekMother(const G4String name)
{
    for (auto it: f_child_and_mother_list) {
        if (it.first == name) {
            return it.second;
        }
    }
    return "";
}

G4String MCPGeoListManager::SeekChild(const G4String name)
{
    for (auto it: f_child_and_mother_list) {
        if (it.second == name) {
            return it.first;
        }
    }
    return "";
}

void MCPGeoListManager::ClearList()
{
    f_solid_list.clear();
    f_logical_list.clear();
    f_placement_list.clear();
    f_child_and_mother_list.clear();
}

void MCPGeoListManager::VerboseGeometryList()
{
    std::cout << "*****************************************" << std::endl;
    std::cout << "Number of Geometries: " << f_child_and_mother_list.size() << std::endl;
    std::cout << "Child\t\t\t\t\tMother" << std::endl;
    for(auto it: f_child_and_mother_list){
        std::cout << it.first << "\t\t\t\t\t" << it.second << std::endl;
    }
    std::cout << "*****************************************" << std::endl;
}

void MCPGeoListManager::VerboseMessengerList()
{
    std::cout << "*****************************************" << std::endl;
    std::cout << "Number of Messengers: " << f_geo_messenger_list.size() << std::endl;
    for(auto it: f_geo_messenger_list){
        std::cout << it->GetName() << std::endl;
    }
    std::cout << "*****************************************" << std::endl;
}

void MCPGeoListManager::VerboseSolidList()
{
    std::cout << "*****************************************" << std::endl;
    std::cout << "Number of Solids: " << f_solid_list.size() << std::endl;
    for(auto it: f_solid_list){
        std::cout << it->GetName() << std::endl;
    }
    std::cout << "*****************************************" << std::endl;
}
void MCPGeoListManager::VerboseLogicalList()
{
    std::cout << "*****************************************" << std::endl;

    std::cout << "Number of Logicals: " << f_logical_list.size() << std::endl;
    for(auto it: f_logical_list){
        std::cout << it->GetName() << std::endl;
    }
    std::cout << "*****************************************" << std::endl;
}
void MCPGeoListManager::VerbosePhysicalList()
{
    std::cout << "*****************************************" << std::endl;
    std::cout << "Number of Physicals: " <<f_placement_list.size() << std::endl;
    for(auto it: f_placement_list){
        std::cout << it->GetName() << std::endl;
    }
    std::cout << "*****************************************" << std::endl;
}

MCPGeoListManager* MCPGeoListManager::GetInstance()
{
    if(!fGeoManager)
    {
        fGeoManager = new MCPGeoListManager();
    }
    return fGeoManager;
}