#ifndef MCPSecEleSpectrum_h
#define MCPSecEleSpectrum_h 1

#include "globals.hh"
#include "G4Material.hh"
#include "G4ParticleDefinition.hh"

#include "MCPParameters.hh"

#include "TH1D.h"
#include "TF1.h"
#include "TRandom.h"

using namespace std;

class MCPSecEleSpectrum
{
    public:

    MCPSecEleSpectrum(/*G4ParticleDefinition* particle*/);
    ~MCPSecEleSpectrum();

    G4double GetSecEnergyER(G4double energy);
    G4double GetSecEnergyRD(G4double energy);
    G4double GetSecEnergyTS(G4double energy);

    private:

    vector<G4double> m_EREnergy;
    vector<G4double> m_ERYield;

    vector<G4double> m_RDEnergy;
    vector<G4double> m_RDYield;

    vector<G4double> m_TSEnergy;
    vector<G4double> m_TSYield;

    TH1D* m_ERSpectrum;
    TH1D* m_RDSpectrum;
    TH1D* m_TSSpectrum;

    TF1* ERSpectrum;
    TF1* RDSpectrum;
    TF1* TSSpectrum;

    MCPParameters* parameters;
    TRandom* random;
};

#endif