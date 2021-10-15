#ifndef MCPPhysicsList_h
#define MCPPhysicsList_h

#include "FTFP_BERT.hh"

#include "MCPParameters.hh"

class MCPPhysicsList : public G4VModularPhysicsList{
    public: 
    MCPPhysicsList(G4int ver=1);
    ~MCPPhysicsList();

    private:
    MCPParameters* parameters;
};

#endif