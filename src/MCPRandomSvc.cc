#include "MCPRandomSvc.hh"
#include "G4RandomTools.hh"

using namespace std;

MCPRandomSvc* MCPRandomSvc::fRandomSvc = 0;
TRandom* MCPRandomSvc::fRandomROOT = 0;

MCPRandomSvc::MCPRandomSvc(){
    fRandomSvc = this;

    fRandomROOT = new TRandom3();
    fRandomROOT->SetSeed(clock());

    G4Random::setTheSeed(clock());
}

MCPRandomSvc* MCPRandomSvc::GetRandomSvc(){
    if(!fRandomSvc){
        fRandomSvc = new MCPRandomSvc();
    }
    return fRandomSvc;
}

TRandom* MCPRandomSvc::GetRandomROOT(){
    if(!fRandomROOT){
        fRandomROOT = new TRandom();
        fRandomROOT->SetSeed(clock());
    }
    return fRandomROOT;
}

void MCPRandomSvc::SetRandomSeedG4(int seed){
    G4Random::setTheSeed(seed);
}

void MCPRandomSvc::SetRandomSeedROOT(int seed){
    fRandomROOT->SetSeed(seed);
}