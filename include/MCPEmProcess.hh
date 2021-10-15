#ifndef MCPEmProcess_h
#define MCPEmProcess_h 1

#include "G4VPhysicsConstructor.hh"
#include "globals.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

class MCPEmProcess : public G4VPhysicsConstructor
{
public:

  explicit MCPEmProcess(G4int ver=1, const G4String& name="");

  ~MCPEmProcess() override;

  void ConstructParticle() override;
  void ConstructProcess() override;

private:
  G4int  verbose;
};

#endif