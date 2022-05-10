#ifndef MCPSecondaryElectron_h
#define MCPSecondaryElectron_h 1

#include "G4VDiscreteProcess.hh"
#include "G4ParticleTable.hh"

#include "TF1.h"
#include "TRandom.h"
#include "TLorentzVector.h"

#include "MCPSecEleYield.hh"
#include "MCPDetectorConstruction.hh"
#include "MCPParameters.hh"
#include "MCPSecEleSpectrum.hh"
#include "MCPHistoManager.hh"
#include "MyRoot.hh"

class MCPSecondaryElectron : public G4VDiscreteProcess
{
    public:

    MCPSecondaryElectron(const G4String& name = "SecondaryElectron",
        G4ProcessType aType = fElectromagnetic);
    
    ~MCPSecondaryElectron();

    G4VParticleChange* PostStepDoIt(
        const G4Track&,
        const G4Step&
    );

    G4double GetMeanFreePath(const G4Track&, G4double, G4ForceCondition*);

    G4bool CheckCondition(const G4Step& aStep);

    void GetDatas(const G4Step* aStep);

    void PrepareSecondary(const G4Track&);

    G4ThreeVector GetNormalDirection(G4ThreeVector position);
    G4ThreeVector GetNormalDirection(G4StepPoint * StepPoint);

    G4ParticleTable* particleTable;
    G4ParticleDefinition* electron;
    G4VParticleChange fParticleChange;
    G4Track* Secondary_tmp;
    vector<G4Track*> Secondary;
    G4String p_name;
    G4DynamicParticle* DP_tmp;
    vector<G4DynamicParticle*> DP;
    TRandom* random;
    
    private:

    MCPSecEleYield* fSecEleYield;
    MCPSecEleSpectrum* fSecEleSpectrum;
    const MCPDetectorConstruction* fDetConstruction;
    MCPParameters* parameters;
    G4int NSecEle;
    enum SecEleType {ER, RD, TS};
    SecEleType type;

    G4int TrackID = -1;

    G4String LastMaterial = "Galactic";
    G4String NowMaterial = "Galactic";

    G4double error = 3e-8*CLHEP::mm;
    G4double Distance;

    TF1* PolarDis;
    TF1* ERSEY;
    TF1* RDSEY;
    TF1* TSSEY;

    MCPHistoManager* fHistoManager;

    MyRoot * p_root;
};

#endif