#ifndef MCPSecEleSpectrum_h
#define MCPSecEleSpectrum_h 1

#include "globals.hh"
#include "G4Material.hh"
#include "G4ParticleDefinition.hh"

#include "MCPParameters.hh"

#include "TH1D.h"
#include "TF1.h"
#include "TRandom.h"
#include "MyRoot.hh"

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

    static double CDF_scatter(double * x, double * par);
    static double sample_scatter(double * x, double * par);

    static double CDF_inscatter(double * x, double * par);
    static double sample_inscatter(double * x, double * par);

    static double CDF_true_secondary(double * x, double * par);
    static double sample_true_secondary(double * x, double * par);

    vector<G4double> m_EREnergy;
    vector<G4double> m_ERYield;

    vector<G4double> m_RDEnergy;
    vector<G4double> m_RDYield;

    vector<G4double> m_TSEnergy;
    vector<G4double> m_TSYield;

    TH1D* m_ERSpectrum;
    TH1D* m_RDSpectrum;
    TH1D* m_TSSpectrum;

    TF1* Sample_ERSpectrum;
    TF1* Sample_RDSpectrum;
    TF1* Sample_TSSpectrum;

    TF1* CDF_ERSpectrum;
    TF1* CDF_RDSpectrum;
    TF1* CDF_TSSpectrum;

    MCPParameters* parameters;
    TRandom* random;
};

#endif