#ifndef MCPSphereMessenger_h
#define MCPSphereMessenger_h 1

#include "G4UImessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWith3VectorAndUnit.hh"

#include "MCPGeoBaseMessenger.hh"
#include "G4RotationMatrix.hh"
class MCPGeoListManager;

class MCPSphereMessenger : public MCPGeoBaseMessenger
{
    public:
        MCPSphereMessenger(G4String name, MCPGeoListManager* listmanager);
        ~MCPSphereMessenger();

        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:    
        G4UIdirectory* fSphereDir;
        G4RotationMatrix* fRotMatrix;
        G4UIcmdWithADoubleAndUnit* SphereRminCmd;
        G4UIcmdWithADoubleAndUnit* SphereRmaxCmd;
        G4UIcmdWithADoubleAndUnit* SphereSPhiCmd;
        G4UIcmdWithADoubleAndUnit* SphereDPhiCmd;
        G4UIcmdWithADoubleAndUnit* SphereSThetaCmd;
        G4UIcmdWithADoubleAndUnit* SphereDThetaCmd;
};

#endif