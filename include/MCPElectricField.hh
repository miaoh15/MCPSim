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
#ifndef MCPElectricField_h
#define MCPElectricField_h 1

#include "globals.hh"
#include "G4ElectricField.hh"

#include "TFile.h"
#include "TTree.h"

#include <vector>

using namespace std;

class MCPElectricField : public G4ElectricField
{
    public:
    MCPElectricField(const G4String filename);
    void GetFieldValue( const G4double Point[4], G4double *Bfield ) const;

    private:
    inline G4bool CheckRange(const G4double Point[4]) const;

    vector< vector< vector<G4double> > > xField;
    vector< vector< vector<G4double> > > yField;
    vector< vector< vector<G4double> > > zField;

    G4int nx, ny, nz;
    G4double minx, maxx, miny, maxy, minz, maxz;
    G4double deltax, deltay, deltaz;
    G4double dx, dy, dz;
};

#endif