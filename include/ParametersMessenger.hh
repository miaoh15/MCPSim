#ifndef PARAMETERSMESSENGER_H
#define PARAMETERSMESSENGER_H 1

#include "G4UImessenger.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIdirectory.hh"

class MCPParameters;

class ParametersMessenger:public G4UImessenger
{
public:
    ParametersMessenger(MCPParameters* par);
    ~ParametersMessenger();
    virtual void SetNewValue(G4UIcommand * cmd, G4String newValue);

private:
    MCPParameters* parptr;
    G4UIdirectory* pardir;
    G4UIcmdWithADoubleAndUnit *CmdThickness;
    G4UIcmdWithADoubleAndUnit *CmdStrength;
    G4UIcmdWithADouble * CmdZoom;
    G4UIcmdWithADouble * CmdTrack;
};
#endif