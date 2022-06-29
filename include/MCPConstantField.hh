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