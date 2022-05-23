#ifndef PROCESSMESSENGER_H
#define PROCESSMESSENGER_H 1

#include "G4UImessenger.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithAString.hh"

class MCPProcessManager;

class ProcessMessenger:public G4UImessenger
{
public:
    ProcessMessenger(MCPProcessManager* pro);
    ~ProcessMessenger();
    virtual void SetNewValue(G4UIcommand * cmd, G4String newValue);

private:
    MCPProcessManager * processmanager;
    G4UIdirectory * prodir;
    G4UIcmdWithAnInteger * RootSeed;
    G4UIcmdWithAnInteger * G4Seed;
    G4UIcmdWithAString * RootFileName;
};

#endif