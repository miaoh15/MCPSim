#ifndef MCPBOXMESSENGER_HH
#define MCPBOXMESSENGER_HH 1

#include "G4UImessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWith3VectorAndUnit.hh"
#include "G4RotationMatrix.hh"

#include "MCPGeoBaseMessenger.hh"


class MCPGeoListManager;

class MCPBoxMessenger : public MCPGeoBaseMessenger
{
    public:
        MCPBoxMessenger(G4String name, MCPGeoListManager* listmanager);
        ~MCPBoxMessenger();

        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:    
        G4RotationMatrix* fRotMatrix;
        G4UIdirectory* fBoxDir;
        G4UIcmdWithADoubleAndUnit* fBoxXCmd;
        G4UIcmdWithADoubleAndUnit* fBoxYCmd;
        G4UIcmdWithADoubleAndUnit* fBoxZCmd;

};

#endif