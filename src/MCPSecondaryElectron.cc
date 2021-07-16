#include "MCPSecondaryElectron.hh"
#include "MCPDetectorConstruction.hh"
#include "MCPAnalysis.hh"

#include "G4LorentzConvertor.hh"

#include "TLorentzVector.h"
#include "TRandom.h"
#include "TF1.h"
#include "TGenPhaseSpace.h"

using namespace std;
using namespace CLHEP;

MCPSecondaryElectron::MCPSecondaryElectron( const G4String& name, G4ProcessType aType)
    : G4VDiscreteProcess(name,aType){
    particleTable = G4ParticleTable::GetParticleTable();
    electron = particleTable->FindParticle("e-");

    fSecEleYield = new MCPSecEleYield(/*electron*/);

    FermiMomentum = new TF1("fermi_momentum","(x<[1])*[0]+(x>[1])*[3]*pow([4]/[3],(x-[1])/([2]-[1]))",0.,1.);
    FermiMomentum->SetParameters(1,0.24,0.8,2e-2,4.5e-4);

    random = new TRandom();
}

MCPSecondaryElectron::~MCPSecondaryElectron(){
}

G4VParticleChange* MCPSecondaryElectron::PostStepDoIt(const G4Track&, const G4Step&){};

G4double MCPSecondaryElectron::GetMeanFreePath(const G4Track&, G4double, G4ForceCondition*){};
