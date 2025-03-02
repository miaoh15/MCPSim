#ifndef MCPCutTubsMessenger_h
#define MCPCutTubsMessenger_h 1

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

class MCPCutTubsMessenger : public MCPGeoBaseMessenger
{
    public:
        MCPCutTubsMessenger(G4String name, MCPGeoListManager* listmanager);
        ~MCPCutTubsMessenger();

        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:    
        G4RotationMatrix* fRotMatrix;
        G4UIdirectory* fCutTubsDir;
        G4UIcmdWithADoubleAndUnit* CutTubsInnerRCmd;
        G4UIcmdWithADoubleAndUnit* CutTubsOuterRCmd;
        G4UIcmdWithADoubleAndUnit* CutTubsStartPhiCmd;
        G4UIcmdWithADoubleAndUnit* CutTubsDeltaPhiCmd;
        G4UIcmdWithADoubleAndUnit* CutTubsZLengthCmd;
        G4UIcmdWith3Vector* CutTubsNegNormCmd;
        G4UIcmdWith3Vector* CutTubsPosNormCmd;
};

#endif