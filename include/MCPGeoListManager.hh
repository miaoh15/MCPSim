#ifndef MCP_GEO_LIST_MANAGER_HH
#define MCP_GEO_LIST_MANAGER_HH 1
#include "G4CSGSolid.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"

#include <vector>

#include "MCPBoxMessenger.hh"
#include "MCPGeoBaseMessenger.hh"
// #include "MCPSphereMessenger.hh"
class G4PVPlacement;
class G4VSolid;

typedef std::vector<G4VSolid*> SolidList;
typedef std::vector<G4LogicalVolume*> LVList;
typedef std::vector<G4Material*> MatList;
typedef std::vector<G4PVPlacement*> PCList;
typedef std::vector<std::pair<G4String, G4String>> CMList;
typedef std::vector<MCPGeoBaseMessenger*>  GMList;

class MCPGeoListManager {
public:
    MCPGeoListManager();
    ~MCPGeoListManager();

    G4VSolid* GetSolid(G4String solid_name);
    G4LogicalVolume* GetLogical(G4String logical_name);
    G4PVPlacement* GetPlacement(G4String physical_name);
    MCPGeoBaseMessenger* GetMessenger(G4String messenger_name);
    void InsertAGeometry(G4String name, G4String mothername);
    void InsertSolid(G4VSolid* solid);
    void InsertLogical(G4LogicalVolume* logical);
    void InsertPlacement(G4PVPlacement* place);
    void InsertMessenger(MCPGeoBaseMessenger* messenger);

    void VerboseGeometryList();
    void VerboseMessengerList();
    void VerboseSolidList();
    void VerboseLogicalList();
    void VerbosePhysicalList();


    inline size_t GetSolidSize() { return f_solid_list.size(); };
    inline size_t GetLogicalSize() { return f_logical_list.size(); };
    inline size_t GetPlacementSize() {return f_placement_list.size(); };
    G4String SeekMother(G4String name);
    G4String SeekChild(G4String name);

    void UpdateGeometry();

    static MCPGeoListManager* GetInstance();


private:
    static MCPGeoListManager* fGeoManager;
    void ClearList();
    SolidList   f_solid_list;
    LVList      f_logical_list;
    PCList      f_placement_list;
    CMList      f_child_and_mother_list;
    GMList      f_geo_messenger_list;

    MCPBoxMessenger*        f_box_messenger;
    // MCPSphereMessenger*     f_sphere_messenger;
};

#endif 