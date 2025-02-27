#ifndef MCPGEOBASEMESSENGER_H
#define MCPGEOBASEMESSENGER_H 1

#include "G4UImessenger.hh"
#include "globals.hh"

class MCPGeoListManager;

class G4UIcmdWithAString;
class G4UIcmdWith3VectorAndUnit;


class G4VSolid;
class G4LogicalVolume;
class G4PVPlacement;

class MCPGeoBaseMessenger : public G4UImessenger
{
  public:
    MCPGeoBaseMessenger(G4String name, MCPGeoListManager* listManager, G4bool createDirectory = true);
    ~MCPGeoBaseMessenger();

    void SetNewValue(G4UIcommand* command, G4String newValue);
    //! Returns the directory base-name
    inline const G4String& GetName() const
      { return mName; }
    //! Returns the directory full-path ( = "/Gate/" + base-name)
    inline const G4String& GetDirectoryName() const
      { return mDirName; }
    //! Returns the directory
    inline G4UIdirectory* GetDirectory() const
      { return pDir; }
    //! Adds a new line to the directory guidance
    void SetDirectoryGuidance(const G4String& guidance);

  protected:
    //! Tells GATE that the geometrical parameters have undergone a minor modification
    //! so that the geometry should be updated
//    virtual void TellGeometryToUpdate();

    //! Tells GATE that the geometrical parameters have undergone a major modification
    //! so that the geometry should be rebuilt
//    virtual void TellGeometryToRebuild();

    //! Tool method: compute a directory full-path based on the geometry base-name

    inline G4String GetMessageName() {return mName;}; const

    inline static G4String ComputeDirectoryName(const G4String& name)
      { return G4String("/MCPGeo/") + name + "/" ; }

    void CreateChildGeo(G4UIcommand* command, G4String newValue);
    void InsertChildGeo(G4UIcommand* command, G4String newValue);
    void SetGeometryPosition(G4UIcommand* command, G4String newValue);
    void SetGeometryRotation(G4UIcommand* command, G4String newValue);
    void SetGeometryMaterial(G4UIcommand* command, G4String newValue);

  protected:
    G4String          	      mName; 	              // Object name

    G4String  	              mDirName;             // Directory full-path ( = "/MCPGeo/" + Object-name)

    G4UIdirectory*            pDir;  	              // Ptr to the directory

    MCPGeoListManager*         fListManager;        // Pointer to the list manager
    G4UIcmdWithAString*        pCreateGeoCmd;  	    // Ptr to the command for creating a new geometry
    G4UIcmdWithAString*        pInsertGeoCmd;  	    // Ptr to the command for insterting a new geometry
    G4UIcmdWith3VectorAndUnit* fPosCmd;
    G4UIcmdWith3VectorAndUnit* fRotCmd;
    G4UIcmdWithAString*        fMatCmd;

    G4String                  mChildGeoName;        // Name of the child geometry to be created

    G4VSolid* sl;
    G4LogicalVolume* lv;
    G4PVPlacement* pv;
};

#endif