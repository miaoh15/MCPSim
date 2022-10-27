#ifndef MCPPARAMETERSMESSENGER_H
#define MCPPARAMETERSMESSENGER_H 1

#include "G4UImessenger.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIcmdWithABool.hh"
#include "G4UIdirectory.hh"

class MCPParameters;

class MCPParametersMessenger:public G4UImessenger
{
public:
    MCPParametersMessenger(MCPParameters* par);
    ~MCPParametersMessenger();
    virtual void SetNewValue(G4UIcommand * cmd, G4String newValue);

private:
    MCPParameters* parptr;
    G4UIdirectory* pardir;
    G4UIcmdWithADoubleAndUnit *CmdThickness;
    G4UIcmdWithABool* CmdSpaceCharge;
    G4UIcmdWithADoubleAndUnit *CmdVoltage;
    G4UIcmdWithADoubleAndUnit *CmdFieldStrength;
    G4UIcmdWithADouble * CmdZoom;
    G4UIcmdWithADouble * CmdTrack;
};
#endif