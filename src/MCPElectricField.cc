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
#include "MCPElectricField.hh"

#include "G4SystemOfUnits.hh"
#include "G4AutoLock.hh"

namespace{
    G4Mutex MCPElectricFieldLock = G4MUTEX_INITIALIZER;
}

using namespace std;

MCPElectricField::MCPElectricField(const G4String filename)
{
    G4double lengthUnit = m;
    G4double fieldUnit = volt/m;

    G4AutoLock lock(&MCPElectricFieldLock);

    TFile *fieldmap = TFile::Open(filename);

    TTree *param = (TTree*)fieldmap->Get("param");
    int _nx, _ny, _nz;
    double _minx, _miny, _minz;
    double _deltax, _deltay, _deltaz;
    param->SetBranchAddress("nx", &_nx);
    param->SetBranchAddress("ny", &_ny);
    param->SetBranchAddress("nz", &_nz);
    param->SetBranchAddress("minx", &_minx);
    param->SetBranchAddress("miny", &_miny);
    param->SetBranchAddress("minz", &_minz);
    param->SetBranchAddress("deltax", &_deltax);
    param->SetBranchAddress("deltay", &_deltay);
    param->SetBranchAddress("deltaz", &_deltaz);

    param->GetEntry(0);
    nx = _nx; ny = _ny; nz = _nz;
    minx = _minx*lengthUnit; miny = _miny*lengthUnit; minz = _minz*lengthUnit;
    deltax = _deltax*lengthUnit; deltay = _deltay*lengthUnit; deltaz = _deltaz*lengthUnit;
    maxx = minx+(nx-1)*deltax; maxy = miny+(ny-1)*deltay; maxz = minz+(nz-1)*deltaz;
    dx = maxx-minx; dy = maxy-miny; dz = maxz-minz;

    xField.resize( nx );
    yField.resize( nx );
    zField.resize( nx );
    for (int ix=0; ix<nx; ix++) {
        xField[ix].resize(ny);
        yField[ix].resize(ny);
        zField[ix].resize(ny);
        for (int iy=0; iy<ny; iy++) {
        xField[ix][iy].resize(nz);
        yField[ix][iy].resize(nz);
        zField[ix][iy].resize(nz);
        }
    }

    double Ex, Ey, Ez;
    TTree* Efield = (TTree*)fieldmap->Get("Efield");
    Efield->SetBranchAddress("Ex", &Ex);
    Efield->SetBranchAddress("Ey", &Ey);
    Efield->SetBranchAddress("Ez", &Ez);

    for(int ix=0; ix<nx; ix++){
        for(int iy=0; iy<ny; iy++){
            for(int iz=0; iz<nz; iz++){
                Efield->GetEntry(ix*(ny*nz)+iy*nz+iz);
                xField[ix][iy][iz] = Ex*fieldUnit;
                yField[ix][iy][iz] = Ey*fieldUnit;
                zField[ix][iy][iz] = Ez*fieldUnit;
            }
        }
    }

    fieldmap->Close();

    lock.unlock();
}

void MCPElectricField::GetFieldValue(const G4double point[4], G4double *Bfield) const {

    if(!CheckRange(point)) { Bfield[0]=0.0; Bfield[1]=0.0; Bfield[2]=0.0; Bfield[3]=0.0; Bfield[4]=0.0; Bfield[5]=0.0; return; }

    double x = point[0];
    double y = point[1];
    double z = point[2];

    double xfraction = (x-minx)/dx;
    double yfraction = (y-miny)/dy;
    double zfraction = (z-minz)/dz;

    double xdindex, ydindex, zdindex;
    double xlocal = ( std::modf(xfraction*(nx-1), &xdindex));
    double ylocal = ( std::modf(yfraction*(ny-1), &ydindex));
    double zlocal = ( std::modf(zfraction*(nz-1), &zdindex));

    int xindex = static_cast<int>(xdindex);
    int yindex = static_cast<int>(ydindex);
    int zindex = static_cast<int>(zdindex);

    Bfield[0] = 0.0;
    Bfield[1] = 0.0;
    Bfield[2] = 0.0;
    Bfield[3] =
      xField[xindex  ][yindex  ][zindex  ] * (1-xlocal) * (1-ylocal) * (1-zlocal) +
      xField[xindex  ][yindex  ][zindex+1] * (1-xlocal) * (1-ylocal) *    zlocal  +
      xField[xindex  ][yindex+1][zindex  ] * (1-xlocal) *    ylocal  * (1-zlocal) +
      xField[xindex  ][yindex+1][zindex+1] * (1-xlocal) *    ylocal  *    zlocal  +
      xField[xindex+1][yindex  ][zindex  ] *    xlocal  * (1-ylocal) * (1-zlocal) +
      xField[xindex+1][yindex  ][zindex+1] *    xlocal  * (1-ylocal) *    zlocal  +
      xField[xindex+1][yindex+1][zindex  ] *    xlocal  *    ylocal  * (1-zlocal) +
      xField[xindex+1][yindex+1][zindex+1] *    xlocal  *    ylocal  *    zlocal ;
    Bfield[4] =
      yField[xindex  ][yindex  ][zindex  ] * (1-xlocal) * (1-ylocal) * (1-zlocal) +
      yField[xindex  ][yindex  ][zindex+1] * (1-xlocal) * (1-ylocal) *    zlocal  +
      yField[xindex  ][yindex+1][zindex  ] * (1-xlocal) *    ylocal  * (1-zlocal) +
      yField[xindex  ][yindex+1][zindex+1] * (1-xlocal) *    ylocal  *    zlocal  +
      yField[xindex+1][yindex  ][zindex  ] *    xlocal  * (1-ylocal) * (1-zlocal) +
      yField[xindex+1][yindex  ][zindex+1] *    xlocal  * (1-ylocal) *    zlocal  +
      yField[xindex+1][yindex+1][zindex  ] *    xlocal  *    ylocal  * (1-zlocal) +
      yField[xindex+1][yindex+1][zindex+1] *    xlocal  *    ylocal  *    zlocal ;
    Bfield[5] =
      zField[xindex  ][yindex  ][zindex  ] * (1-xlocal) * (1-ylocal) * (1-zlocal) +
      zField[xindex  ][yindex  ][zindex+1] * (1-xlocal) * (1-ylocal) *    zlocal  +
      zField[xindex  ][yindex+1][zindex  ] * (1-xlocal) *    ylocal  * (1-zlocal) +
      zField[xindex  ][yindex+1][zindex+1] * (1-xlocal) *    ylocal  *    zlocal  +
      zField[xindex+1][yindex  ][zindex  ] *    xlocal  * (1-ylocal) * (1-zlocal) +
      zField[xindex+1][yindex  ][zindex+1] *    xlocal  * (1-ylocal) *    zlocal  +
      zField[xindex+1][yindex+1][zindex  ] *    xlocal  *    ylocal  * (1-zlocal) +
      zField[xindex+1][yindex+1][zindex+1] *    xlocal  *    ylocal  *    zlocal ;
}

inline G4bool MCPElectricField::CheckRange(const G4double point[4]) const {
    return  point[0]>minx && point[0]<maxx &&
            point[1]>miny && point[1]<maxy &&
            point[2]>minz && point[2]<maxz;
}