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
    auto parameters = new MCPParameters();
    TorusCenter = TorusCenterVector;
    // Torus sector center angle
    G4double torus_theta = 2 * TMath::ASin((parameters->m_MCP_thickness/2.0)/ parameters->m_pRtor);
    FieldStrength = parameters->m_Voltage / (parameters->m_pRtor*torus_theta);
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
