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
#ifndef MCPConstantField_h
#define MCPConstantField_h 1

#include "G4ElectricField.hh"

#include "MCPParameters.hh"
#include "MCPSpaceCharge.hh"

class MCPConstantField : public G4ElectricField
{
    public:
    MCPConstantField();
    void GetFieldValue( const G4double Point[4], G4double *Bfield ) const;

    private:
    MCPParameters* parameters;
    MCPSpaceCharge* spaceCharge;

    double OriStrength;
};

#endif