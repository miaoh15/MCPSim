#ifndef MCPTrapMessenger_h
#define MCPTrapMessenger_h 1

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

class MCPTrapMessenger : public MCPGeoBaseMessenger
{
    public:
        MCPTrapMessenger(G4String name, MCPGeoListManager* listmanager);
        ~MCPTrapMessenger();

        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:    
        double* GetTrapOriginalParams();
        G4RotationMatrix* fRotMatrix;
        G4UIdirectory* fTrapDir;
        G4UIcmdWithADoubleAndUnit* TrapDzCmd;
        G4UIcmdWithADoubleAndUnit* TrapThetaCmd;
        G4UIcmdWithADoubleAndUnit* TrapPhiCmd;
        G4UIcmdWithADoubleAndUnit* TrapDy1Cmd;
        G4UIcmdWithADoubleAndUnit* TrapDx1Cmd;
        G4UIcmdWithADoubleAndUnit* TrapDx2Cmd;
        G4UIcmdWithADoubleAndUnit* TrapAlp1Cmd;
        G4UIcmdWithADoubleAndUnit* TrapDy2Cmd;
        G4UIcmdWithADoubleAndUnit* TrapDx3Cmd;
        G4UIcmdWithADoubleAndUnit* TrapDx4Cmd;
        G4UIcmdWithADoubleAndUnit* TrapAlp2Cmd;
};

#endif