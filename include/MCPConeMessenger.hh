#ifndef MCPConeMessenger_h
#define MCPConeMessenger_h 1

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

class MCPConeMessenger : public MCPGeoBaseMessenger
{
    public:
        MCPConeMessenger(G4String name, MCPGeoListManager* listmanager);
        ~MCPConeMessenger();

        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:    
        G4RotationMatrix* fRotMatrix;
        G4UIdirectory* fConeDir;
        G4UIcmdWithADoubleAndUnit* ConeHeightCmd;
        G4UIcmdWithADoubleAndUnit* ConeRmin1Cmd;
        G4UIcmdWithADoubleAndUnit* ConeRmax1Cmd;
        G4UIcmdWithADoubleAndUnit* ConeRmin2Cmd;
        G4UIcmdWithADoubleAndUnit* ConeRmax2Cmd;
        G4UIcmdWithADoubleAndUnit* ConeSPhiCmd;
        G4UIcmdWithADoubleAndUnit* ConeDPhiCmd;
};

#endif