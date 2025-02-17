/* ====================================================================
* This program is free software: you can redistribute it and/or modify 
* it under the terms of the GNU General Public License as published by 
* the Free Software Foundation, either version 3 of the License, or 
* (at your option) any later version.
* 
* This program is distributed in the hope that it will be useful, 
* but WITHOUT ANY WARRANTY; without even the implied warranty of 
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the 
* GNU General Public License for more details.
* 
* You should have received a copy of the GNU General Public License 
* along with this program. If not, see <https://www.gnu.org/licenses/>.
* ======================================================================
* 
* Author: Huaxing Peng
* Email: penghuaxing@ihep.ac.cn
* Author: Han Miao
* Email: miaohan@ihep.ac.cn
*/ 
#include "MCPParametersMessenger.hh"
#include "MCPParameters.hh"

#include "G4StateManager.hh"
#include "G4UIcmdWithAnInteger.hh"

MCPParametersMessenger::MCPParametersMessenger(MCPParameters* par)
    :G4UImessenger(), parptr(par)
{
    G4String bdir = "/MCP/";
    G4String dir1 = "MCPGeoPar/";
    G4String dir2 = "MCPCurveChannelPar/";
    G4String dir3 = "DetGeoPar/";
    G4String dir4 = "WorldGeoPar/";
    G4String dir5 = "EMPar/";
    G4String dir6 = "ParticlePar/";
    G4String dir7 = "PhysicsPar/";
    G4String dir8 = "MiscPar/";
    baseDir = new G4UIdirectory(bdir);
    baseDir->SetGuidance("Set MCP Parameters Values");
    pardir1 = new G4UIdirectory((bdir+dir1).c_str());
    pardir1->SetGuidance("Set MCP Geometry Parameters");
    pardir2 = new G4UIdirectory((bdir+dir2).c_str());
    pardir2->SetGuidance("Set MCP Curve Channel Parameters");
    pardir3 = new G4UIdirectory((bdir+dir3).c_str());
    pardir3->SetGuidance("Set Detector Geometry Parameters");
    pardir4 = new G4UIdirectory((bdir+dir4).c_str());
    pardir4->SetGuidance("Set World Geometry Parameters");
    pardir5 = new G4UIdirectory((bdir+dir5).c_str());
    pardir5->SetGuidance("Set EM Parameters");
    pardir6 = new G4UIdirectory((bdir+dir6).c_str());
    pardir6->SetGuidance("Set Particle Gun Parameters");
    pardir7 = new G4UIdirectory((bdir+dir7).c_str());
    pardir7->SetGuidance("Set Physics Parameters");
    pardir8 = new G4UIdirectory((bdir+dir8).c_str());
    pardir8->SetGuidance("Set Miscellaneous Parameters");

    CmdMCPThickness = new G4UIcmdWithADoubleAndUnit((bdir+dir1+"thickness").c_str(), this);
    CmdMCPThickness->SetGuidance("Set MCP thickness");
    CmdMCPThickness->SetParameterName("thickness", true, false);
    CmdMCPThickness->SetDefaultValue(0.48);
    CmdMCPThickness->SetDefaultUnit("mm");
    // CmdThickness->AvailableForStates(G4State_PreInit);

    CmdMCPRadius = new G4UIcmdWithADoubleAndUnit((bdir+dir1+"radius").c_str(), this);
    CmdMCPRadius->SetGuidance("Set MCP radius");
    CmdMCPRadius->SetParameterName("radius", true, false);
    CmdMCPRadius->SetDefaultValue(18e-2);
    CmdMCPRadius->SetDefaultUnit("mm");
    // CmdThickness->AvailableForStates(G4State_PreInit);

    CmdHoleRadius = new G4UIcmdWithADoubleAndUnit((bdir+dir1+"holeRadius").c_str(), this);
    CmdHoleRadius->SetGuidance("Set MCP hole radius");
    CmdHoleRadius->SetParameterName("hole radius", true, false);
    CmdHoleRadius->SetDefaultValue(10);
    CmdHoleRadius->SetDefaultUnit("um");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdHoleRotation = new G4UIcmdWithADoubleAndUnit((bdir+dir1+"holeAngle").c_str(), this);
    CmdHoleRotation->SetGuidance("Set MCP hole rotational angle");
    CmdHoleRotation->SetParameterName("hole angle", true, false);
    CmdHoleRotation->SetDefaultValue(5.5);
    CmdHoleRotation->SetDefaultUnit("deg");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdElectrodeThickness = new G4UIcmdWithADoubleAndUnit((bdir+dir1+"electrodeThickness").c_str(), this);
    CmdElectrodeThickness->SetGuidance("Set MCP electrode thickness");
    CmdElectrodeThickness->SetParameterName("electrode thickness", true, false);
    CmdElectrodeThickness->SetDefaultValue(3);
    CmdElectrodeThickness->SetDefaultUnit("um");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdElectrodeDepthInHole = new G4UIcmdWithADoubleAndUnit((bdir+dir1+"electrodeDepthInHole").c_str(), this);
    CmdElectrodeDepthInHole->SetGuidance("Set MCP electrode depth in hole");
    CmdElectrodeDepthInHole->SetParameterName("electrode depth in hole", true, false);
    CmdElectrodeDepthInHole->SetDefaultValue(3);
    CmdElectrodeDepthInHole->SetDefaultUnit("um");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdElectrodeThickInHole = new G4UIcmdWithADoubleAndUnit((bdir+dir1+"electrodeThickInHole").c_str(), this);
    CmdElectrodeThickInHole->SetGuidance("Set MCP electrode thick in hole");
    CmdElectrodeThickInHole->SetParameterName("electrode thick in hole", true, false);
    CmdElectrodeThickInHole->SetDefaultValue(0.2);
    CmdElectrodeThickInHole->SetDefaultUnit("um");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdDistanceHole = new G4UIcmdWithADoubleAndUnit((bdir+dir1+"distanceHole").c_str(), this);
    CmdDistanceHole->SetGuidance("Set MCP distance to hole");
    CmdDistanceHole->SetParameterName("distance to hole", true, false);
    CmdDistanceHole->SetDefaultValue(30);
    CmdDistanceHole->SetDefaultUnit("um");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdAngleOfHoleDis = new G4UIcmdWithADoubleAndUnit((bdir+dir1+"angleHole").c_str(), this);
    CmdAngleOfHoleDis->SetGuidance("Set MCP hole distribution angle");
    CmdAngleOfHoleDis->SetParameterName("angle of hole", true, false);
    CmdAngleOfHoleDis->SetDefaultValue(60);
    CmdAngleOfHoleDis->SetDefaultUnit("deg");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdRadiusTorus = new G4UIcmdWithADoubleAndUnit((bdir+dir2+"torusRadius").c_str(), this);
    CmdRadiusTorus->SetGuidance("Set curved MCP torus radius");
    CmdRadiusTorus->SetParameterName("torus radius", true, false);
    CmdRadiusTorus->SetDefaultValue(1.5);
    CmdRadiusTorus->SetDefaultUnit("mm");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdDetectorThickness = new G4UIcmdWithADoubleAndUnit((bdir+dir3+"detectorThick").c_str(), this);
    CmdDetectorThickness->SetGuidance("Set detector thickness");
    CmdDetectorThickness->SetParameterName("detector thickness", true, false);
    CmdDetectorThickness->SetDefaultValue(0.01);
    CmdDetectorThickness->SetDefaultUnit("mm");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdWorldLength = new G4UIcmdWithADoubleAndUnit((bdir+dir3+"worldLength").c_str(), this);
    CmdWorldLength->SetGuidance("Set world length");
    CmdWorldLength->SetParameterName("world length", true, false);
    CmdWorldLength->SetDefaultValue(1);
    CmdWorldLength->SetDefaultUnit("m");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdWorldRadius = new G4UIcmdWithADoubleAndUnit((bdir+dir3+"worldRadius").c_str(), this);
    CmdWorldRadius->SetGuidance("Set world radius");
    CmdWorldRadius->SetParameterName("world radius", true, false);
    CmdWorldRadius->SetDefaultValue(1);
    CmdWorldRadius->SetDefaultUnit("m");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdElectricField = new G4UIcmdWithABool((bdir+dir5+"electricField").c_str(), this);
    CmdElectricField->SetGuidance("Set electric field");
    CmdElectricField->SetParameterName("electric field", true, false);
    CmdElectricField->SetDefaultValue(false);
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdFieldType = new G4UIcmdWithAString((bdir+dir5+"fieldType").c_str(), this);
    CmdFieldType->SetGuidance("Set electric field type");
    CmdFieldType->SetParameterName("field type", true, false);
    CmdFieldType->SetDefaultValue("Uniform");
    // CmdHoleRotation->SetDefaultUnit("mm");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdFieldMap = new G4UIcmdWithAString((bdir+dir5+"fieldType").c_str(), this);
    CmdFieldMap->SetGuidance("Set electric field map file path");
    CmdFieldMap->SetParameterName("field map", true, false);
    // CmdHoleRotation->SetDefaultValue(false);
    // CmdHoleRotation->SetDefaultUnit("mm");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdVoltage = new G4UIcmdWithADoubleAndUnit((bdir+dir5+"voltage").c_str(), this);
    CmdVoltage->SetGuidance("Set MCP applied voltage");
    CmdVoltage->SetParameterName("applied voltage", true, false);
    CmdVoltage->SetDefaultValue(400);
    CmdVoltage->SetDefaultUnit("volt");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdStrength = new G4UIcmdWithADoubleAndUnit((bdir+dir5+"fieldStrength").c_str(), this);
    CmdStrength->SetGuidance("Set MCP channel field strength");
    CmdStrength->SetParameterName("field strength", true, false);
    CmdStrength->SetDefaultValue(400);
    // CmdStrength->SetDefaultUnit("volt/cm");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdSourceType = new G4UIcmdWithAString((bdir+dir6+"sourceType").c_str(), this);
    CmdSourceType->SetGuidance("Set source type (GPS or particleGun)");
    CmdSourceType->SetParameterName("source type", true, false);
    CmdSourceType->SetDefaultValue("GPS");
    // CmdVoltage->SetDefaultUnit("volt");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdParticleType = new G4UIcmdWithAString((bdir+dir6+"particle").c_str(), this);
    CmdParticleType->SetGuidance("Set gun particle type");
    CmdParticleType->SetParameterName("particle type", true, false);
    CmdParticleType->SetDefaultValue("e-");
    // CmdParticleType->SetDefaultUnit("volt");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdSourceEnergy = new G4UIcmdWithADoubleAndUnit((bdir+dir6+"energy").c_str(), this);
    CmdSourceEnergy->SetGuidance("Set gun particle energy");
    CmdSourceEnergy->SetParameterName("particle energy", true, false);
    CmdSourceEnergy->SetDefaultValue(100);
    CmdSourceEnergy->SetDefaultUnit("eV");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdSourcePosition = new G4UIcmdWith3VectorAndUnit((bdir+dir6+"position").c_str(), this);
    CmdSourcePosition->SetGuidance("Set gun position");
    CmdSourcePosition->SetParameterName("position x", "position y", "position z", true, false);
    CmdSourcePosition->SetDefaultValue(G4ThreeVector(0,0,0));
    CmdSourcePosition->SetDefaultUnit("m");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdSourcePositionZ = new G4UIcmdWithADoubleAndUnit((bdir+dir6+"positionZ").c_str(), this);
    CmdSourcePositionZ->SetGuidance("Set gun position z");
    CmdSourcePositionZ->SetParameterName("position z", true, false);
    CmdSourcePositionZ->SetDefaultValue(0);
    CmdSourcePositionZ->SetDefaultUnit("m");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdSourceDirection = new G4UIcmdWith3Vector((bdir+dir6+"direction").c_str(), this);
    CmdSourceDirection->SetGuidance("Set gun direction");
    CmdSourceDirection->SetParameterName("direction x", "direction y", "direction z", true, false);
    CmdSourceDirection->SetDefaultValue(G4ThreeVector());
    // CmdSourceDirection->SetDefaultUnit("m");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdMaxTracks = new G4UIcmdWithAnInteger((bdir+dir8+"maxTrack").c_str(), this);
    CmdMaxTracks->SetGuidance("Set simulation max track number");
    CmdMaxTracks->SetParameterName("max track", true, false);
    CmdMaxTracks->SetDefaultValue(-1);
    // CmdVoltage->SetDefaultUnit("m");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdVerbose = new G4UIcmdWithAnInteger((bdir+dir8+"verbose").c_str(), this);
    CmdVerbose->SetGuidance("Set output versbose level");
    CmdVerbose->SetParameterName("verbose", true, false);
    CmdVerbose->SetDefaultValue(1);
    // CmdVoltage->SetDefaultUnit("m");
    // CmdThickness->AvailableForStates(G4State_PreInit);
    CmdZoom = new G4UIcmdWithADouble((bdir+dir8+"zoom").c_str(), this);
    CmdZoom->SetGuidance("Set Zoom Scale");
    CmdZoom->SetParameterName("zoom", true, false);
    CmdZoom->SetDefaultValue(1);
    // CmdZoom->AvailableForStates(G4State_PreInit);

}

MCPParametersMessenger::~MCPParametersMessenger()
{
        // MCPParameters* parptr;
    delete   baseDir;
    delete   pardir1;
    delete   pardir2;
    delete   pardir3;
    delete   pardir4;
    delete   pardir5;
    delete   pardir6;
    delete   pardir7;
    delete   pardir8;
    delete   CmdMCPThickness;
    delete   CmdMCPRadius;
    delete   CmdHoleRadius;
    delete   CmdHoleRotation;
    delete   CmdElectrodeThickness;
    delete   CmdElectrodeDepthInHole;
    delete   CmdElectrodeThickInHole;
    delete   CmdDistanceHole;
    delete   CmdAngleOfHoleDis;
    delete   CmdRadiusTorus;
    delete   CmdTorusCenterX;
    delete   CmdDetectorThickness;
    delete   CmdWorldLength;
    delete   CmdWorldRadius;
    delete   CmdElectricField;
    delete   CmdFieldType;
    delete   CmdFieldMap;
    delete   CmdVoltage;
    delete   CmdStrength;
    delete   CmdEMProcess;
    delete   CmdEMOption;
    delete   CmdSourceType;
    delete   CmdParticleType;
    delete   CmdSourceEnergy;
    delete   CmdSourcePositionZ;
    delete   CmdSourcePosition;
    delete   CmdSourceDirection;
    delete   CmdMaxTracks;
    delete   CmdVerbose;
    delete   CmdZoom;

}

void MCPParametersMessenger::SetNewValue(G4UIcommand * cmd, G4String newValue)
{
    if (cmd == CmdMCPThickness)
    {
        parptr->SetMCPThinckness(CmdMCPThickness->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdMCPRadius)
    {
        parptr->SetMCPRadius(CmdMCPRadius->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdHoleRadius)
    {
        parptr->SetHoleRadius(CmdHoleRadius->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdHoleRotation)
    {
        parptr->SetHoleRotate(CmdHoleRotation->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdElectrodeThickness)
    {
        parptr->SetElectrodeThickness(CmdElectrodeThickness->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdElectrodeDepthInHole)
    {
        parptr->SetElectrodeDepthInHole(CmdElectrodeDepthInHole->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdElectrodeThickInHole)
    {
        parptr->SetElectrodeThickInHole(CmdElectrodeThickInHole->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdDistanceHole)
    {
        parptr->SetDistanceHole(CmdDistanceHole->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdAngleOfHoleDis)
    {
        parptr->SetAngleHole(CmdAngleOfHoleDis->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdRadiusTorus)
    {
        parptr->SetTorusRadius(CmdRadiusTorus->GetNewDoubleValue(newValue));
    }
    // if (cmd == CmdDetectorThickness)
    // {
    //     parptr->SetElectrodeThickness(CmdElectrodeThickness->GetNewDoubleValue(newValue));
    // }
    if (cmd == CmdWorldLength)
    {
        parptr->SetWorldLength(CmdWorldLength->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdWorldRadius)
    {
        parptr->SetWorldRadius(CmdWorldRadius->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdElectricField)
    {
        parptr->SetElectricField(CmdElectricField->GetNewBoolValue(newValue));
    }
    if (cmd == CmdFieldType)
    {
        parptr->SetFieldType(newValue);
    }
    if (cmd == CmdFieldMap)
    {
        parptr->SetFieldMap(newValue);
    }
    if (cmd == CmdVoltage)
    {
        parptr->SetVoltage(CmdVoltage->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdStrength)
    {
        parptr->SetFieldStrength(CmdStrength->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdSourceType)
    {
        parptr->SetSourceType(newValue);
    }
    if (cmd == CmdParticleType)
    {
        parptr->SetParticle(newValue);
    }
    if (cmd == CmdSourceEnergy)
    {
        parptr->SetEnergy(CmdSourceEnergy->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdSourcePositionZ)
    {
        parptr->SetPositionZ(CmdSourcePositionZ->GetNewDoubleValue(newValue));
    }
    if (cmd == CmdSourcePosition)
    {
        parptr->SetPosition(CmdSourcePosition->GetNew3VectorValue(newValue));
    }
    if (cmd == CmdSourceDirection)
    {
        parptr->SetDirection(CmdSourceDirection->GetNew3VectorValue(newValue));
    }
    if (cmd == CmdMaxTracks)
    {
        parptr->SetMaxTracks(CmdMaxTracks->GetNewIntValue(newValue));
    }
    if (cmd == CmdVerbose)
    {
        // parptr->SetVerbose(CmdMaxTracks->GetNewIntValue(newValue));
    }
    if (cmd == CmdZoom)
    {
        parptr->SetZoomValue(CmdZoom->GetNewDoubleValue(newValue));
    }
}