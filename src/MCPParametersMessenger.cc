#include "MCPParametersMessenger.hh"
#include "MCPParameters.hh"

#include "G4StateManager.hh"

MCPParametersMessenger::MCPParametersMessenger(MCPParameters* par)
    :G4UImessenger(), parptr(par)
{
    pardir = new G4UIdirectory("/mypar/");
    pardir->SetGuidance("Set Parameter Value");

    CmdThickness = new G4UIcmdWithADoubleAndUnit("/mypar/thickness", this);
    CmdThickness->SetGuidance("Set MCP thickness");
    CmdThickness->SetParameterName("thickness", true, false);
    CmdThickness->SetDefaultValue(0.48);
    CmdThickness->SetDefaultUnit("mm");
    // CmdThickness->AvailableForStates(G4State_PreInit);

    CmdStrength = new G4UIcmdWithADoubleAndUnit("/mypar/electric", this);
    CmdStrength->SetGuidance("Set Electroc Field Strength");
    CmdStrength->SetParameterName("strength", true, false);
    CmdStrength->SetDefaultValue(800);
    CmdStrength->SetDefaultUnit("V/m");
    // CmdThickness->AvailableForStates(G4State_PreInit);

    CmdZoom = new G4UIcmdWithADouble("/mypar/zoom", this);
    CmdZoom->SetGuidance("Set Zoom Scale");
    CmdZoom->SetParameterName("zoom", true, false);
    CmdZoom->SetDefaultValue(1);
    // CmdZoom->AvailableForStates(G4State_PreInit);

    CmdTrack = new G4UIcmdWithADouble("/mypar/track", this);
    CmdTrack->SetGuidance("Set Max Track Number");
    CmdTrack->SetParameterName("track", true, false);
    CmdTrack->SetDefaultValue(100000);
    // CmdTrack->AvailableForStates(G4State_PreInit);
}

MCPParametersMessenger::~MCPParametersMessenger()
{
    delete pardir;
    delete CmdThickness;
    delete CmdStrength;
    delete CmdTrack;
    delete CmdZoom;
}

void MCPParametersMessenger::SetNewValue(G4UIcommand * cmd, G4String newValue)
{
    if (cmd == CmdThickness)
    {
        parptr->SetMcpThinckness(CmdThickness->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdStrength)
    {
        parptr->SetFieldStrength(CmdStrength->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdZoom)
    {
        parptr->SetZoomValue(CmdZoom->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdTrack)
    {
        parptr->SetMaxTrackNum(CmdTrack->GetNewDoubleValue(newValue));
    }
}