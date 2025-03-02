#ifndef MCPTorusMessenger_h
#define MCPTorusMessenger_h 1

#include "G4UImessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWith3VectorAndUnit.hh"
#include "G4RotationMatrix.hh"
#include "G4UIcmdWith3Vector.hh"

#include "MCPGeoBaseMessenger.hh"


class MCPGeoListManager;

class MCPTorusMessenger : public MCPGeoBaseMessenger
{
    public:
        MCPTorusMessenger(G4String name, MCPGeoListManager* listmanager);
        ~MCPTorusMessenger();

        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:    
        double* GetTorusOriginalParams();
        G4RotationMatrix* fRotMatrix;
        G4UIdirectory* fTorusDir;
        G4UIcmdWithADoubleAndUnit* TorusInnerRCmd;
        G4UIcmdWithADoubleAndUnit* TorusOuterRCmd;
        G4UIcmdWithADoubleAndUnit* TorusStartPhiCmd;
        G4UIcmdWithADoubleAndUnit* TorusDeltaPhiCmd;
        G4UIcmdWithADoubleAndUnit* TorusTorusRCmd;
};

#endif