#ifndef MCPRandomSvc_h
#define MCPRandomSvc_h 1

#include "TRandom3.h"

class MCPRandomSvc{

    public:
    MCPRandomSvc();

    static MCPRandomSvc* GetRandomSvc();
    void SetRandomSeedROOT(int seed);
    void SetRandomSeedG4(int seed);
    static TRandom* GetRandomROOT();

    private:
    static MCPRandomSvc* fRandomSvc;
    static TRandom* fRandomROOT;

};

#endif