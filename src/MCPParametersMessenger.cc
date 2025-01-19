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

    CmdVoltage = new G4UIcmdWithADoubleAndUnit("/mypar/voltage", this);
    CmdVoltage->SetGuidance("Set voltage");
    CmdVoltage->SetParameterName("voltage", true, false);
    CmdVoltage->SetDefaultValue(400);
    CmdVoltage->SetDefaultUnit("V");
    // CmdThickness->AvailableForStates(G4State_PreInit);

    CmdFieldStrength = new G4UIcmdWithADoubleAndUnit("/mypar/electric", this);
    CmdFieldStrength->SetGuidance("Set Field Strength");
    CmdFieldStrength->SetParameterName("electric", true, false);
    CmdFieldStrength->SetDefaultValue(3e6);
    CmdFieldStrength->SetDefaultUnit("V/m");

    CmdSpaceCharge = new G4UIcmdWithABool("/mypar/spaceCharge", this);
    CmdSpaceCharge->SetGuidance("Set Space charge effect");
    CmdSpaceCharge->SetParameterName("spaceCharge", true, false);
    CmdVoltage->SetDefaultValue(false);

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
    delete CmdVoltage;
    delete CmdSpaceCharge;
    delete CmdTrack;
    delete CmdZoom;
}

void MCPParametersMessenger::SetNewValue(G4UIcommand * cmd, G4String newValue)
{
    if (cmd == CmdThickness)
    {
        parptr->SetMCPThinckness(CmdThickness->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdVoltage)
    {
        parptr->SetVoltage(CmdVoltage->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdFieldStrength)
    {
        parptr->SetFieldStrength(CmdFieldStrength->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdSpaceCharge)
    {
        // parptr->SetSpaceCharge(CmdSpaceCharge->GetNewBoolValue(newValue));
    }
    if (cmd == CmdZoom)
    {
        parptr->SetZoomValue(CmdZoom->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdTrack)
    {
        parptr->SetMaxTracks(CmdTrack->GetNewDoubleValue(newValue));
    }
}