/// \file MCPActionInitialization.hh
/// \brief Definition of the MCPActionInitialization class

#ifndef MCPActionInitialization_h
#define MCPActionInitialization_h 1

#include "G4VUserActionInitialization.hh"

/// Action initialization class.

class MCPActionInitialization : public G4VUserActionInitialization
{
  public:
    MCPActionInitialization();
    virtual ~MCPActionInitialization();

    virtual void BuildForMaster() const;
    virtual void Build() const;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif

    
