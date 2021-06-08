#ifndef MCPCHCrossSection_h
#define MCPCHCrossSection_h 1

#include "globals.hh"
#include "G4Material.hh"
#include "G4ParticleDefinition.hh"

using namespace std;

class MCPCHCrossSection
{
    public:

    MCPCHCrossSection(G4ParticleDefinition* particle);
    ~MCPCHCrossSection();

    G4double GetMicroCrossSection(G4double sqrt_S);

    private:
    vector<G4double> CrossSectionStore;
    vector<G4double> sqrt_S;
};

#endif