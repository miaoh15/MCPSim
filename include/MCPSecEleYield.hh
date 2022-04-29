#ifndef MCPSecEleYield_h
#define MCPSecEleYield_h 1

#include "globals.hh"
#include "G4Material.hh"
#include "G4ParticleDefinition.hh"
#include "MCPParameters.hh"

#include "TSpline.h"

using namespace std;

class MCPSecEleYield
{
    public:

    MCPSecEleYield(/*G4ParticleDefinition* particle*/);
    ~MCPSecEleYield();

    G4double GetYieldER(G4double energy);
    G4double GetYieldRD(G4double energy);
    G4double GetYieldTS(G4double energy);
    G4double GetTotalInitYield(G4double energy);

    private:

    vector<G4double> m_EREnergy;
    vector<G4double> m_ERYield;

    vector<G4double> m_RDEnergy;
    vector<G4double> m_RDYield;

    vector<G4double> m_TSEnergy;
    vector<G4double> m_TSYield;

    TSpline3* spERSEY;
    TSpline3* spRDSEY;
    TSpline3* spTSSEY;

    MCPParameters* parameters;
};

#endif