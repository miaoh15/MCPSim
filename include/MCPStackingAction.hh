#ifndef MCPStackingAction_h
#define MCPStackingAction_h 1

#include "G4UserStackingAction.hh"

#include "MCPParameters.hh"

class G4Track;
class MCPSteppingAction;

class MCPStackingAction : public G4UserStackingAction
{
public:
  MCPStackingAction();
  virtual ~MCPStackingAction();

public:
  virtual G4ClassificationOfNewTrack ClassifyNewTrack(const G4Track* aTrack);
  virtual void NewStage();

private:
  MCPParameters* parameters;
};

#endif