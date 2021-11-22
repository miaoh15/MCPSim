#include "MCPSecondaryElectron.hh"
#include "MCPDetectorConstruction.hh"
#include "MCPAnalysis.hh"
#include "MCPRandomSvc.hh"

#include "G4LorentzConvertor.hh"
#include "G4SystemOfUnits.hh"
#include "G4VSolid.hh"
#include "G4TouchableHistoryHandle.hh"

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
    fSecEleSpectrum = new MCPSecEleSpectrum();

    random = MCPRandomSvc::GetRandomSvc()->GetRandomROOT();

    parameters = MCPParameters::GetParameters();    

    PolarDis = new TF1("PolarDistribution", "exp(-[0]*[1]/cos(x))", 0., pi/2.);
    PolarDis->SetParameters(1., 1.);

    const MCPDetectorConstruction* detectorConstruction = new MCPDetectorConstruction();
    fDetConstruction = detectorConstruction;

    fHistoManager = MCPHistoManager::GetHistoManager();
}

MCPSecondaryElectron::~MCPSecondaryElectron(){
}

G4VParticleChange* MCPSecondaryElectron::PostStepDoIt(const G4Track& track, const G4Step& step){
    fParticleChange.Initialize(track);

    //cout<<"Process condition: "<<CheckCondition(step)<<endl;

    if(CheckCondition(step)){
        GetDatas(&step);
        PrepareSecondary(track);

        for(long unsigned int i=0; i<Secondary.size(); i++){
            fParticleChange.AddSecondary(Secondary.at(i));
            fParticleChange.ProposeTrackStatus(fStopAndKill);
            if(parameters->Verbose >= 3) cout<<"Secondary electron has been created !!!"<<endl;
        }
    }
    else{
        fParticleChange.ProposeTrackStatus(/*track.GetTrackStatus()*/fStopAndKill);
    }
    return &fParticleChange;
}

/*G4bool MCPSecondaryElectron::CheckCondition(const G4Step& step){

    cout<<"Step Status: "<<step.GetPostStepPoint()->GetStepStatus()<<endl;
    G4bool condition = false;
    G4Track* track = step.GetTrack();
    if(track->GetTrackID()!=1){
        if(track->GetParticleDefinition()->GetPDGEncoding()!=11) return false;
    }

    //cout<<"lalala -1"<<endl;

    if(track->GetKineticEnergy()>=10*keV) return false;

    if(NowMaterial=="Emmision_Material"){
        //if(step.GetPostStepPoint()->GetStepStatus()==1 ){
            if(LastMaterial=="Galactic") condition = true;
            else if(LastMaterial=="Emmision_Material"){
                if(track->GetCreatorProcess()->GetProcessName()=="SecondaryElectron") {
                    condition = true;
                }
                else return false;
            }
            else return false;
    }
    else return false;
            if(condition){
                    G4ThreeVector position = step.GetPostStepPoint()->GetPosition();
                    G4ThreeVector momentum = track->GetMomentum();
                    G4double theta = momentum.angle(-GetNormalDirection(position));

                    G4double energy = track->GetKineticEnergy();
                    G4double coefficient = exp(parameters->m_LoverLambda*(1-cos(theta)));
                    G4double ERInitYield = coefficient*fSecEleYield->GetYieldER(energy);
                    G4double RDInitYield = coefficient*fSecEleYield->GetYieldRD(energy);
                    G4double TSInitYield = coefficient*fSecEleYield->GetYieldTS(energy);

                    cout<<"coefficient: "<<coefficient<<endl;
                    //cout<<"ERInitYield: "<<ERInitYield<<endl;
                    //cout<<"RDInitYield: "<<RDInitYield<<endl;
                    //cout<<"TSInitYield: "<<TSInitYield<<endl;

                    G4double ERYieldD = -1.;
                    G4double RDYieldD = -1.;
                    G4double TSYieldD = -1.;
                    if(ERInitYield == 0.){
                        ERYieldD = 0.;
                    }
                    else{
                        while(ERYieldD<0.){
                            ERYieldD = random->Gaus(ERInitYield, ERInitYield);
                            cout<<"ERYieldD: "<<ERYieldD<<endl;
                        }
                    }

                    if(RDInitYield == 0.){
                        RDYieldD = 0.;
                    }
                    else{
                        while(RDYieldD<0.){
                            RDYieldD = random->Gaus(RDInitYield, RDInitYield);
                            cout<<"RDYieldD: "<<RDYieldD<<endl;
                        }
                    }

                    if(TSInitYield == 0.){
                        TSYieldD = 0.;
                    }
                    else{
                        while(TSYieldD<0.){
                            TSYieldD = random->Gaus(TSInitYield, TSInitYield);
                            cout<<"TSYieldD: "<<TSYieldD<<endl;
                        }
                    }

                    //TSYieldD = 2.;

                    SecEleType gen = ERYieldD>RDYieldD?ER:RD;
                    G4double tmp = ERYieldD>RDYieldD?ERYieldD:RDYieldD;
                    gen = tmp>TSYieldD?gen:TS;

                    NSecEle = 0;
                    if(gen == ER){
                        NSecEle = random->Poisson(ERInitYield);
                        NSecEle = 1;
                        if(NSecEle == 0) return false;
                        else {
                            condition = true;
                            type = ER;
                        }
                    }
                    else if(gen == RD){
                        NSecEle = random->Poisson(RDInitYield);
                        NSecEle = 1;
                        if(NSecEle == 0) return false;
                        else {
                            condition = true;
                            type = RD;
                        }
                    }
                    else if(gen == TS){
                        NSecEle = random->Poisson(TSInitYield);
                        //NSecEle = 2;
                        if(NSecEle == 0) return false;
                        else {
                            condition = true;
                            type = TS;
                        }
                    }
                    else return false;
            //}
            //else return false;
            }
            else return false;
    //}
    //else return false;

    cout<<"NSecEle: "<<NSecEle<<endl;

    return condition;
}*/

G4bool MCPSecondaryElectron::CheckCondition(const G4Step& step){

    if(parameters->Verbose >=4) cout<<"Step Status: "<<step.GetPostStepPoint()->GetStepStatus()<<endl;
    G4bool condition = false;
    G4Track* track = step.GetTrack();
    if(track->GetTrackID()!=1){
        if(track->GetParticleDefinition()->GetPDGEncoding()!=11) return false;
    }

    //cout<<"lalala -1"<<endl;

    if(track->GetKineticEnergy()>=10*keV) return false;

    if(NowMaterial=="Emmision_Material"){
        //if(step.GetPostStepPoint()->GetStepStatus()==1 ){
            if(LastMaterial=="Galactic") condition = true;
            else if(LastMaterial=="Emmision_Material"){
                if(track->GetCreatorProcess()->GetProcessName()=="SecondaryElectron") {
                    condition = true;
                }
                else return false;
            }
            else return false;
    }
    else return false;
            if(condition){
                    G4ThreeVector position = step.GetPostStepPoint()->GetPosition();
                    G4ThreeVector momentum = track->GetMomentum();
                    G4double theta = momentum.angle(-GetNormalDirection(position));

                    G4double energy = track->GetKineticEnergy();
                    G4double coefficient = exp(parameters->m_LoverLambda*(1-cos(theta)));
                    G4double ERSampleYield = fSecEleYield->GetYieldER(energy);
                    G4double RDSampleYield = fSecEleYield->GetYieldRD(energy);
                    G4double TSSampleYield = fSecEleYield->GetYieldTS(energy);
                    //G4double ERInitYield = coefficient*ERSampleYield;
                    //G4double RDInitYield = coefficient*RDSampleYield;
                    G4double TSInitYield = coefficient*TSSampleYield;

                    G4double prob = random->Uniform();

                    SecEleType gen;
                    
                    if(prob<ERSampleYield) gen = ER;
                    else if(prob>=ERSampleYield&&prob<(ERSampleYield+RDSampleYield)) gen = RD;
                    else gen = TS;

                    if(parameters->Verbose>=4) cout<<"coefficient: "<<coefficient<<endl;
                    //cout<<"ERInitYield: "<<ERInitYield<<endl;
                    //cout<<"RDInitYield: "<<RDInitYield<<endl;
                    //cout<<"TSInitYield: "<<TSInitYield<<endl;

                    NSecEle = 0;
                    if(gen == ER){
                        NSecEle = 1;
                        condition = true;
                        type = ER;
                    }
                    else if(gen == RD){
                        NSecEle = 1;
                        condition = true;
                        type = RD;
                    }
                    else if(gen == TS){
                        NSecEle = random->Poisson(TSInitYield/(1-ERSampleYield-RDSampleYield));
                        //NSecEle = 2;
                        if(NSecEle == 0) return false;
                        else {
                            condition = true;
                            type = TS;
                        }
                    }
                    else return false;
            //}
            //else return false;
            }
            else return false;
    //}
    //else return false;

    if(parameters->Verbose>=4) cout<<"NSecEle: "<<NSecEle<<endl;

    return condition;
}

G4double MCPSecondaryElectron::GetMeanFreePath(const G4Track& track, G4double, G4ForceCondition*){

    G4double MeanFreePath;

    if(track.GetKineticEnergy()>10.*keV) MeanFreePath = DBL_MAX;

    if(track.GetTrackID()!=TrackID){
        TrackID = track.GetTrackID();
        LastMaterial = track.GetLogicalVolumeAtVertex()->GetMaterial()->GetName();
    }
    else LastMaterial = NowMaterial;

    NowMaterial = track.GetStep()->GetPostStepPoint()->GetPhysicalVolume()->GetLogicalVolume()->GetMaterial()->GetName();

    if(parameters->Verbose>=4){
        cout<<"LastMaterial: "<<LastMaterial<<endl;
        cout<<"NowMaterial: "<<NowMaterial<<endl;
    }

    if(NowMaterial=="Emmision_Material"){
        if(LastMaterial=="Galactic") MeanFreePath = 0*mm;
        else if(LastMaterial=="Emmision_Material"){
            if(track.GetCreatorProcess()->GetProcessName()=="SecondaryElectron") MeanFreePath = 0*mm;
            else MeanFreePath = 1e20*mm;
        }
        else MeanFreePath = 1e20*mm;
    }
    else MeanFreePath = 1e20*mm;

    /*G4Material* mat = track.GetMaterial();
    G4double Z=0., A=0.;

    G4int NofEle = (G4int)mat->GetNumberOfElements();
    const G4ElementVector* material = mat->GetElementVector();
    const G4double* fraction = mat->GetFractionVector();

    for(G4int i=0; i<NofEle; i++){
        Z += material->at(i)->GetZ()*fraction[i];
        A += material->at(i)->GetA()*fraction[i];    
    }

    MeanFreePath = 1/((mat->GetDensity()/(g/cm3))*Avogadro*(Z/(A/(g/mole))));*/

    /*cout<<"error: "<<abs(Distance-parameters->m_hole_radius)<<endl;

    if(track.GetTrackID() == 1){
    if(abs(Distance-parameters->m_hole_radius)<error&&track.GetParticleDefinition()->GetPDGEncoding()==11){
        if(Distance_Vert<10*error) {MeanFreePath = 1e20*mm;
        cout<<"Distance_Vert: "<<Distance_Vert<<endl;}
        else MeanFreePath = 1e-10*mm;
    }
    else MeanFreePath = 1e20*mm;
    }
    if(track.GetTrackID()!=1) MeanFreePath = 1e-10*mm;*/

    if(parameters->Verbose>=4) std::cout<<"MeanFreePath: "<<MeanFreePath<<endl;

    return MeanFreePath;
}

void MCPSecondaryElectron::PrepareSecondary(const G4Track& track){
    Secondary.clear();
/*    for(int i=0; i<Secondary.size(); i++){
        delete Secondary.at(i);
    }*/
    for(long unsigned int i=0; i<DP.size(); i++){
        Secondary_tmp = new G4Track(DP.at(i),track.GetGlobalTime(), track.GetPosition());
        Secondary.push_back(Secondary_tmp);
        //fHistoManager->FillSec(Secondary_tmp);
//        delete DP.at(i);
    }
}

void MCPSecondaryElectron::GetDatas(const G4Step* step){
    
    G4ThreeVector position = step->GetPostStepPoint()->GetPosition();

    G4double energy = step->GetTrack()->GetKineticEnergy();

    G4double TotalEnergy = 20*keV;
    G4double EleMass = electron->GetPDGMass();

    //while(TotalEnergy>energy){
        DP.clear();
        TotalEnergy = 0.;
        if(parameters->Verbose>=4) cout<<"type: "<<type<<endl;
        if(type == ER){
            for(int i=0; i<NSecEle; i++){
                G4double SecEnergy = fSecEleSpectrum->GetSecEnergyER(energy);
                G4double InvEnergy = SecEnergy+EleMass;
                G4double SecMom = sqrt(InvEnergy*InvEnergy-EleMass*EleMass);
                G4double theta = PolarDis->GetRandom(random, nullptr);
                G4double phi = random->Uniform(0., 2*pi);
                G4ThreeVector Mom(SecMom*sin(theta)*cos(phi), SecMom*sin(theta)*sin(phi), SecMom*cos(theta));
                //Mom.rotateUz(GetNormalDirection(step->GetPostStepPoint()->GetPosition()).unit());
                Mom.rotateUz(GetNormalDirection(step->GetPostStepPoint()).unit());

                G4LorentzVector Electron(Mom, InvEnergy);
                DP_tmp = new G4DynamicParticle(electron, Electron);
                TotalEnergy += SecEnergy;
                DP.push_back(DP_tmp);
                //fHistoManager->FillDP(DP_tmp);
            }
        }
        else if(type == RD){
            for(int i=0; i<NSecEle; i++){
                G4double SecEnergy = fSecEleSpectrum->GetSecEnergyRD(energy);
                G4double InvEnergy = SecEnergy+EleMass;
                G4double SecMom = sqrt(InvEnergy*InvEnergy-EleMass*EleMass);
                G4double theta = PolarDis->GetRandom(random, nullptr);
                G4double phi = random->Uniform(0., 2*pi);
                G4ThreeVector Mom(SecMom*sin(theta)*cos(phi), SecMom*sin(theta)*sin(phi), SecMom*cos(theta));
                //Mom.rotateUz(GetNormalDirection(step->GetPostStepPoint()->GetPosition()).unit());
                Mom.rotateUz(GetNormalDirection(step->GetPostStepPoint()).unit());

                G4LorentzVector Electron(Mom, InvEnergy);
                DP_tmp = new G4DynamicParticle(electron, Electron);
                TotalEnergy += SecEnergy;
                DP.push_back(DP_tmp);
                //fHistoManager->FillDP(DP_tmp);
            }
        }
        else if(type == TS){
            for(int i=0; i<NSecEle; i++){
                G4double SecEnergy = fSecEleSpectrum->GetSecEnergyTS(energy);
                G4double InvEnergy = SecEnergy+EleMass;
                G4double SecMom = sqrt(InvEnergy*InvEnergy-EleMass*EleMass);
                G4double theta = PolarDis->GetRandom(random, nullptr);
                G4double phi = random->Uniform(0., 2*pi);
                G4ThreeVector Mom(SecMom*sin(theta)*cos(phi), SecMom*sin(theta)*sin(phi), SecMom*cos(theta));
                //Mom.rotateUz(GetNormalDirection(step->GetPostStepPoint()->GetPosition()).unit());
                Mom.rotateUz(GetNormalDirection(step->GetPostStepPoint()).unit());

                G4LorentzVector Electron(Mom, InvEnergy);
                DP_tmp = new G4DynamicParticle(electron, Electron);
                TotalEnergy += SecEnergy;
                DP.push_back(DP_tmp);
                //fHistoManager->FillDP(DP_tmp);
            }
        }
        else cout<<"Fatal Error: type has not been got properly !!!"<<endl;
    //}
}

G4ThreeVector MCPSecondaryElectron::GetNormalDirection(G4StepPoint * StepPoint)
{

    auto touchable = StepPoint->GetTouchable();
	auto solid = touchable->GetSolid();
	auto worldPos = StepPoint->GetPosition();
	auto localPos = touchable->GetHistory()->GetTopTransform().TransformPoint(worldPos);
	auto localnormal = solid->SurfaceNormal(localPos);

    return localnormal;
}

G4ThreeVector MCPSecondaryElectron::GetNormalDirection(G4ThreeVector x0){

    G4ThreeVector x1 = G4ThreeVector(0.,0.,0.);
    G4ThreeVector x2 = x1+fDetConstruction->AxisDirection;
    G4double k = -((x1.x()-x0.x())*(x2.x()-x1.x())+(x1.y()-x0.y())*(x2.y()-x1.y())+(x1.z()-x0.z())*(x2.z()-x1.z()))/((x2.x()-x1.x())*(x2.x()-x1.x())+(x2.y()-x1.y())*(x2.y()-x1.y())+(x2.z()-x1.z())*(x2.z()-x1.z()));
    G4ThreeVector xN = G4ThreeVector(k*(x2.x()-x1.x())+x1.x(), k*(x2.y()-x1.y())+x1.y(), k*(x2.z()-x1.z())+x1.z());

    return xN-x0;
}
