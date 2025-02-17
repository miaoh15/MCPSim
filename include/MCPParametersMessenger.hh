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
#ifndef MCPPARAMETERSMESSENGER_H
#define MCPPARAMETERSMESSENGER_H 1

#include "G4UImessenger.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIcmdWithABool.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWith3VectorAndUnit.hh"
#include "G4UIcmdWith3Vector.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithAnInteger.hh"


class MCPParameters;

class MCPParametersMessenger:public G4UImessenger
{
public:
    MCPParametersMessenger(MCPParameters* par);
    ~MCPParametersMessenger();
    virtual void SetNewValue(G4UIcommand * cmd, G4String newValue);

private:
    MCPParameters* parptr;
    G4UIdirectory* baseDir;
    G4UIdirectory* pardir1;
    G4UIdirectory* pardir2;
    G4UIdirectory* pardir3;
    G4UIdirectory* pardir4;
    G4UIdirectory* pardir5;
    G4UIdirectory* pardir6;
    G4UIdirectory* pardir7;
    G4UIdirectory* pardir8;
    G4UIcmdWithADoubleAndUnit   *CmdMCPThickness;
    G4UIcmdWithADoubleAndUnit   *CmdMCPRadius;
    G4UIcmdWithADoubleAndUnit   *CmdHoleRadius;
    G4UIcmdWithADoubleAndUnit   *CmdHoleRotation;
    G4UIcmdWithADoubleAndUnit   *CmdElectrodeThickness;
    G4UIcmdWithADoubleAndUnit   *CmdElectrodeDepthInHole;
    G4UIcmdWithADoubleAndUnit   *CmdElectrodeThickInHole;
    G4UIcmdWithADoubleAndUnit   *CmdDistanceHole;
    G4UIcmdWithADoubleAndUnit   *CmdAngleOfHoleDis;
    G4UIcmdWithADoubleAndUnit   *CmdRadiusTorus;
    G4UIcmdWithADoubleAndUnit   *CmdTorusCenterX;
    G4UIcmdWithADoubleAndUnit   *CmdDetectorThickness;
    G4UIcmdWithADoubleAndUnit   *CmdWorldLength;
    G4UIcmdWithADoubleAndUnit   *CmdWorldRadius;
    G4UIcmdWithABool            *CmdElectricField;
    G4UIcmdWithAString          *CmdFieldType;
    G4UIcmdWithAString          *CmdFieldMap;
    G4UIcmdWithADoubleAndUnit   *CmdVoltage;
    G4UIcmdWithADoubleAndUnit   *CmdStrength;
    G4UIcmdWithABool            *CmdEMProcess;
    G4UIcmdWithADoubleAndUnit   *CmdEMOption;
    G4UIcmdWithAString          *CmdSourceType;
    G4UIcmdWithAString          *CmdParticleType;
    G4UIcmdWithADoubleAndUnit   *CmdSourceEnergy;
    G4UIcmdWithADoubleAndUnit   *CmdSourcePositionZ;
    G4UIcmdWith3VectorAndUnit   *CmdSourcePosition;
    G4UIcmdWith3Vector          *CmdSourceDirection;
    G4UIcmdWithAnInteger        *CmdMaxTracks;
    G4UIcmdWithAnInteger        *CmdVerbose;
    G4UIcmdWithADouble          *CmdZoom

;
};
#endif
