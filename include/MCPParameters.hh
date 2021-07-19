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

    /* Geometry */
    const G4double m_MCP_thickness = 0.38*mm;
    const G4double m_MCP_radius = 3e-2*mm;
    const G4double m_hole_radius = 3e-3*mm;
    const G4double m_hole_length = 1*mm;
    const G4double m_hole_rotate = 6.; //Unit: degree

    /* World */
    const G4double m_world_length = 1.*mm;
    const G4double m_world_radius = 0.1*mm;

    /* Electric Field */
    const G4bool   m_ElectricField = true;
    const G4double m_Strength = 500/0.38*(volt/mm);

    // Physics
    const G4bool m_EMProcess = true;
    const G4int m_EMOption = -1;

    // Particle Gun
    const G4String m_particle = "e-";
    const G4double m_energy = 7000*eV;
    const G4double m_positionZ = -m_MCP_thickness/2;

    // Parameters for SEY

    /* General */
    const G4double m_LoverLambda = 1.;
    const G4double m_Ep = m_energy;

    /* Elastic reflected electron */
    const G4double m_ERSigma = 2.0;

    /* Rediffesed electron */
    const G4double m_RDq = 0.5;

    /* True secondary electron */
    G4double m_TSRho = 2.;
    G4double m_TSKappa = 3.;

    // Parameters for polar distribution
    const G4double m_c = 1.;

    // Simulation Settings
    const G4int m_MaxTracks = 5000;

};

#endif