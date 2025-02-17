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
#include "MCPCurveElectricField.hh"
#include "MCPParameters.hh"

#include "G4SystemOfUnits.hh"
#include "G4AutoLock.hh"
#include "TMath.h"

const G4double pi = 3.1415926;

namespace{
    G4Mutex MCPElectricFieldLock = G4MUTEX_INITIALIZER;
}

using namespace std;

MCPCurveElectricField::MCPCurveElectricField(const G4ThreeVector TorusCenterVector): G4ElectricField()
{
    parameters_ptr = MCPParameters::GetParameters();
    TorusCenter = TorusCenterVector;
    // Torus sector center angle
    G4double torus_theta = 2 * TMath::ASin((parameters_ptr->m_MCP_thickness/2.0)/parameters_ptr->m_pRtor);
    FieldStrength = parameters_ptr->m_Voltage / (parameters_ptr->m_pRtor*torus_theta);
    cout << "The voltage is: " << parameters_ptr->m_Voltage / volt << " Voltage"<< endl;
    cout << "The field strength is: " << FieldStrength << endl;
}


void MCPCurveElectricField::GetFieldValue(const G4double point[4], G4double *Bfield) const {

    double x = point[0];
    double y = point[1];
    double z = point[2];

    G4ThreeVector TargetVector = G4ThreeVector (x, y, z);
    G4ThreeVector R_vector = TargetVector - TorusCenter;
    R_vector.setY(0);
    auto ElectricFieldVector = FieldStrength * R_vector.rotateY(-pi/2.0).unit();
//    cout << "x: " << setw(20) << point[0] << setw(20) << "z: " << point[2] << endl;
//    cout << "Ex: " << setw(20) << ElectricFieldVector.x() << setw(20) << "Ez: " << ElectricFieldVector.z() << endl;


    Bfield[0] = 0.0;
    Bfield[1] = 0.0;
    Bfield[2] = 0.0;
    Bfield[3] = ElectricFieldVector.x();
    Bfield[4] = ElectricFieldVector.y();
    Bfield[5] = ElectricFieldVector.z();
}
