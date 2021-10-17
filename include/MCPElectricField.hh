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