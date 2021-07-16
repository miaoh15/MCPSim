//file MCPParameters.hh
//Modified by Miao Han, May 3rd, 2019

#ifndef MCPParameters_h
#define MCPParameters_h 1

#include "globals.hh"
#include "G4SystemOfUnits.hh"

using namespace CLHEP;
using namespace std;

class MCPParameters
{
    public:

    MCPParameters();
    ~MCPParameters();

    // Geometry
    const G4double m_MCP_thickness = 0.38*mm;
    const G4double m_MCP_radius = 3e-2*mm;
    const G4double m_hole_radius = 3e-3*mm;
    const G4double m_hole_length = 1*mm;
    const G4double m_hole_rotate = 6.; //Unit: degree

    const G4double m_world_length = 2*mm;
    const G4double m_world_radius = 0.1*m;

    // Particle Gun
    const G4String m_particle = "e-";
    const G4double m_energy = 7*keV;

    // Parameters for PDF
    const G4double m_ERLoverLambda = 1.;
    const G4double m_EREp = 7000*eV;
    /* Elastic reflected electron */
    const G4double m_ERSigma = 2.0*eV;
    /* Rediffesed electron */
    const G4double m_RDq = 0.5;
    /* True secondary electron */
    vector<G4double> m_TSRho;
    vector<G4double> m_TSKappa;
    vector<G4double> m_TSInitSpec;

};

#endif