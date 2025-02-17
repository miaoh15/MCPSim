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
#include "MCPConstantField.hh"

#include "G4SystemOfUnits.hh"
#include "G4AutoLock.hh"

#include "TMath.h"

namespace{
    G4Mutex MCPElectricFieldLock = G4MUTEX_INITIALIZER;
}

using namespace std;

MCPConstantField::MCPConstantField(){
    parameters = MCPParameters::GetParameters();
    OriStrength = parameters->m_Strength;

    spaceCharge = new MCPSpaceCharge();
}

void MCPConstantField::GetFieldValue(const G4double point[4], G4double *Bfield) const
{
    Bfield[0] = 0.;
    Bfield[1] = 0.;
    Bfield[2] = 0.;        
    Bfield[3] = 0.;
//    Bfield[4] = sin(CLHEP::pi*parameters->m_hole_rotate/180)*OriStrength*spaceCharge->GetWeight(point[2]+parameters->m_MCP_thickness/2.);
//    Bfield[5] = -cos(CLHEP::pi*parameters->m_hole_rotate/180)*OriStrength*spaceCharge->GetWeight(point[2]+parameters->m_MCP_thickness/2.);
// use spline to describe electric field changing
    Bfield[4] = sin(CLHEP::pi*parameters->m_hole_rotate/180.0)*OriStrength*spaceCharge->GetWeightFromSpline((point[2]+parameters->m_MCP_thickness/2.0)/(parameters->m_hole_radius*2.0) );
    Bfield[5] = -cos(CLHEP::pi*parameters->m_hole_rotate/180.0)*OriStrength*spaceCharge->GetWeightFromSpline((point[2]+parameters->m_MCP_thickness/2.0)/(parameters->m_hole_radius*2.0));
//    cout << "Get into MCPConstant Field" << endl;
//    cout << "OriStength: " << OriStrength << endl;
}