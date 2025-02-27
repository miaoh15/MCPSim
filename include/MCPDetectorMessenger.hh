
#ifndef DetectorMessenger_h
#define DetectorMessenger_h 1

#include "G4UImessenger.hh"
#include "globals.hh"
#include "MCPGeoBaseMessenger.hh"

class MCPDetectorConstruction;
class G4UIdirectory;
class G4UIcmdWithAString;
class G4UIcmdWith3VectorAndUnit;
class G4UIcmdWithADouble;
class G4VSolid;
class G4LogicalVolume;
class G4VPhysicalVolume;
class G4PVPlacement;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

/// Messenger class that defines commands for DetectorConstruction.
///
/// It implements commands:
/// - /transform/setMethod method

class MCPDetectorMessenger: public G4UImessenger
{
  public:
    MCPDetectorMessenger(MCPDetectorConstruction* );
   ~MCPDetectorMessenger();
    
    virtual void SetNewValue(G4UIcommand* command, G4String newValue);
    
  private:
    MCPDetectorConstruction*   fDetectorConstruction;
    G4UIdirectory*             fDirectory;
    G4UIcmdWithAString*        fSetMethodCmd;
    G4UIcmdWithAString*        pWorldInitilizeCmd;
    G4UIcmdWithAString*        pUpdateGeoCmd;
    MCPGeoListManager*         fListManager;

    G4VSolid * sl;
    G4LogicalVolume * lv;
    G4PVPlacement* pv;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif

