#ifndef MCPEllipsoidMessenger_h
#define MCPEllipsoidMessenger_h 1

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

class MCPEllipsoidMessenger : public MCPGeoBaseMessenger
{
    public:
        MCPEllipsoidMessenger(G4String name, MCPGeoListManager* listmanager);
        ~MCPEllipsoidMessenger();

        void SetNewValue(G4UIcommand* command, G4String newValue);
        double* GetEllipsoidOriginalParams();

    private:    
        double* GetTorusOriginalParams();
        G4RotationMatrix* fRotMatrix;
        G4UIdirectory* fEllipsoidDir;
        G4UIcmdWithADoubleAndUnit* EllipsoHalfxCmd;
        G4UIcmdWithADoubleAndUnit* EllipsoHalfyCmd;
        G4UIcmdWithADoubleAndUnit* EllipsoHalfzCmd;
        G4UIcmdWithADoubleAndUnit* EllipsoBottomCutzCmd;
        G4UIcmdWithADoubleAndUnit* EllipsoTopCutzCmd;

};

#endif