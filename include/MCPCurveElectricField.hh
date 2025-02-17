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

#ifndef MCP_MCPCURVEELECTRICFIELD_H
#define MCP_MCPCURVEELECTRICFIELD_H 1


#include "globals.hh"
#include "G4ElectricField.hh"
#include "G4ThreeVector.hh"

#include "TFile.h"
#include "TTree.h"

#include <vector>
#include "MCPParameters.hh"

using namespace std;

class MCPCurveElectricField: public G4ElectricField
{
public:
    // Curve Channel Electric Field
    MCPCurveElectricField(const G4ThreeVector TorusCenterVector);
    void GetFieldValue( const G4double Point[4], G4double *Bfield ) const;

private:
    G4ThreeVector TorusCenter;
    MCPParameters * parameters_ptr;
    G4double FieldStrength;
};
#endif //MCP_MCPCURVEELECTRICFIELD_H
