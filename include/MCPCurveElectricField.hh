//
// Created by zwei on 22-11-18.
//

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
