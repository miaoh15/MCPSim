/* ====================================================================
* This program is free software: you can redistribute it and/or modify 
* it under the terms of the GNU General Public License as published by 
* the Free Software Foundation, either version 3 of the License, or 
* (at your option) any later version.
* 
* This program is distributed in the hope that it will be useful, 
* but WITHOUT ANY WARRANTY; without even the implied warranty of 
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the 
* GNU General Public License for more details.
* 
* You should have received a copy of the GNU General Public License 
* along with this program. If not, see <https://www.gnu.org/licenses/>.
* ======================================================================
* 
* Author: Huaxing Peng
* Email: penghuaxing@ihep.ac.cn
* Author: Han Miao
* Email: miaohan@ihep.ac.cn
*/ 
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
#include <iomanip>
#include "G4AnalysisManager.hh"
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

    if(CheckCondition(step)){
        GetDatas(&step);
        PrepareSecondary(track);

        if(Secondary.size()==0){
            fParticleChange.ProposeTrackStatus(track.GetTrackStatus()/*fStopAndKill*/);
        }

        G4int thisID = track.GetTrackID();
        auto rootManager = G4AnalysisManager::Instance();
        rootManager->FillNtupleIColumn(1, 0, thisID);
        rootManager->FillNtupleIColumn(1, 1, type);
        rootManager->AddNtupleRow(1);

        for(long unsigned int i=0; i<Secondary.size(); i++){
            fParticleChange.AddSecondary(Secondary.at(i));
            fParticleChange.ProposeTrackStatus(fStopAndKill);
            if(parameters->Verbose >= 3) cout<<"Secondary electron has been created !!!"<<endl;

//            if (thisID == 51 || thisID == 69)
//            {
//                G4cout << "Find track ID: " << thisID << G4endl;
//                G4cout << "secondary type: " << type << G4endl;
//                G4cout << "TrackID: " << thisID + 1 + i << " Generate By " << type << "  type" << G4endl;
//            }
        }
    }
    else{
        fParticleChange.ProposeTrackStatus(track.GetTrackStatus()/*fStopAndKill*/);
    }
    return &fParticleChange;
}

G4bool MCPSecondaryElectron::CheckCondition(const G4Step& step){

    if(parameters->Verbose >=4) cout<<"Step Status: "<<step.GetPostStepPoint()->GetStepStatus()<<endl;
    G4bool condition = false;
    G4Track* track = step.GetTrack();
    if(track->GetTrackID()!=1){
        if(track->GetParticleDefinition()->GetPDGEncoding()!=11) return false;
    }

    if(track->GetKineticEnergy()>=10*keV) return false;

    if(NowMaterial=="Emmision_Material"){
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
            G4double theta;
            if(!parameters->m_model_for_dev)
            {
                theta = momentum.angle(-GetNormalDirection(step.GetPostStepPoint()));
            }
            else
            {
                theta = momentum.angle(G4ThreeVector(0., 0., 1.));
            }

            G4double energy = track->GetKineticEnergy();
            G4double coefficient = exp(parameters->m_LoverLambda*(1-cos(theta)));
            G4double ERSampleYield = fSecEleYield->GetYieldER(energy, true);
            G4double RDSampleYield = fSecEleYield->GetYieldRD(energy, true);
//            G4double TSSampleYield = fSecEleYield->GetYieldTS(energy, true);
            G4double TSSampleYield = fSecEleYield->GetYieldTSFromTotal(energy, true, theta);
            G4double TSInitYield = coefficient*TSSampleYield;

            G4double prob = random->Uniform();

            SecEleType gen;
            
            if(prob<ERSampleYield) gen = ER;
            else if(prob>=ERSampleYield&&prob<(ERSampleYield+RDSampleYield)) gen = RD;
            else gen = TS;

            if(parameters->Verbose>=4) cout<<"coefficient: "<<coefficient<<endl;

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
                if(NSecEle == 0) return false;
                else {
                    condition = true;
                    type = TS;
                }
            }
            else return false;
        }
        else return false;

    if(parameters->Verbose>=4) cout<<"NSecEle: "<<NSecEle<<endl;

    return condition;
}

G4double MCPSecondaryElectron::GetMeanFreePath(const G4Track& track, G4double, G4ForceCondition*){

    G4double MeanFreePath;

    if(track.GetKineticEnergy()>10.*keV) return DBL_MAX;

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
            if((track.GetKineticEnergy()/eV)<1e4 
                && track.GetTrackID()!=1 
                && track.GetCreatorProcess()->GetProcessName()=="SecondaryElectron"){
                MeanFreePath = 0*mm;
                }
            else MeanFreePath = DBL_MAX;
        }
        else MeanFreePath = DBL_MAX;
    }
    else MeanFreePath = DBL_MAX;

    if(parameters->Verbose>=4) std::cout<<"MeanFreePath: "<<MeanFreePath<<endl;

    return MeanFreePath;
}

void MCPSecondaryElectron::PrepareSecondary(const G4Track& track){
    Secondary.clear();

    for(long unsigned int i=0; i<DP.size(); i++){
        Secondary_tmp = new G4Track(DP.at(i),track.GetGlobalTime(), track.GetPosition());
        Secondary.push_back(Secondary_tmp);
    }
}

void MCPSecondaryElectron::GetDatas(const G4Step* step){
    
    G4ThreeVector position = step->GetPostStepPoint()->GetPosition();

    G4double energy = step->GetTrack()->GetKineticEnergy();

    G4double TotalEnergy = 20*keV;
    G4double EleMass = electron->GetPDGMass();

    int count=0;
    int loop_num = 0;           //能量守恒，抽样循环次数
    while(TotalEnergy>energy){
        if(count > 0){
            for(long unsigned int i=0; i<DP.size(); i++){
                delete DP.at(i);
            }
        }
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
                Mom.rotateUz(GetNormalDirection(step->GetPostStepPoint()).unit());

                G4LorentzVector Electron(Mom, InvEnergy);
                DP_tmp = new G4DynamicParticle(electron, Electron);
                TotalEnergy += SecEnergy;
                DP.push_back(DP_tmp);
                //fHistoManager->FillDP(DP_tmp);
//                cout << "Sec Particle " << i + 1 << ": " << SecEnergy / eV << endl;
            }
            if (step->GetTrack()->GetTrackID() == 367 || step->GetTrack()->GetTrackID() == 372 || step->GetTrack()->GetTrackID() == 328)
            {
                cout << "input energy: " << energy / eV << endl;
                cout << "num secondary: " << NSecEle << endl;
                for(int ss= 0; ss< NSecEle; ss++)
                {
                    cout << setw(15) << left << DP.at(ss)->GetKineticEnergy() /eV << "\t";
                }
                cout << "\n";
            }
//            cout << "input energy: " << energy / eV << endl;
//            cout << "Total energy: " << TotalEnergy / eV << endl;
        }
        else cout<<"Fatal Error: type has not been got properly !!!"<<endl;

        count++;
        loop_num++;
        if (loop_num >= 10000 && type == TS)
        {
            loop_num = 0;
            G4ThreeVector momentum = step->GetTrack()->GetMomentum();
            G4double theta = momentum.angle(-GetNormalDirection(step->GetPostStepPoint()));
            G4double coefficient = exp(parameters->m_LoverLambda*(1-cos(theta)));
            G4double ERSampleYield = fSecEleYield->GetYieldER(energy, true);
            G4double RDSampleYield = fSecEleYield->GetYieldRD(energy, true);
//            G4double TSSampleYield = fSecEleYield->GetYieldTS(energy, true);
            G4double TSSampleYield = fSecEleYield->GetYieldTSFromTotal(energy, true);
            G4double TSInitYield = coefficient*TSSampleYield;
            NSecEle = random->Poisson(TSInitYield/(1-ERSampleYield-RDSampleYield));
            cout << "**************************\nReSample Poission !!\n*******************************\n";
            cout << "NSecEle: " << NSecEle << endl;
        }
    }
}

G4ThreeVector MCPSecondaryElectron::GetNormalDirection(G4StepPoint * StepPoint)
{

    auto touchable = StepPoint->GetTouchable();
	auto solid = touchable->GetSolid();
	auto worldPos = StepPoint->GetPosition();
	auto localPos = touchable->GetHistory()->GetTopTransform().TransformPoint(worldPos);
	auto locNormal = solid->SurfaceNormal(localPos);
    auto SolidRotMat = touchable->GetRotation();
    auto SolidRotMatInv = SolidRotMat->inverse();
    auto worldNormal = locNormal.transform(SolidRotMatInv);
//    cout << "**************************************************" << endl;
//    cout << "world normal: " << worldNormal << endl;
//    cout << "world position: " << StepPoint->GetPosition() << endl;
//    cout << "local normal: " << locNormal << endl;
//    cout << "local position: " << localPos << endl;
//    cout << "Solid Rotate Mat: " << *SolidRotMat << endl;
//    cout << "**************************************************" << endl;
    return worldNormal;
}

G4ThreeVector MCPSecondaryElectron::GetNormalDirection(G4ThreeVector x0){

    G4ThreeVector x1 = G4ThreeVector(0.,0.,0.);
    G4ThreeVector x2 = x1+fDetConstruction->AxisDirection;
    G4double k = -((x1.x()-x0.x())*(x2.x()-x1.x())+(x1.y()-x0.y())*(x2.y()-x1.y())+(x1.z()-x0.z())*(x2.z()-x1.z()))/((x2.x()-x1.x())*(x2.x()-x1.x())+(x2.y()-x1.y())*(x2.y()-x1.y())+(x2.z()-x1.z())*(x2.z()-x1.z()));
    G4ThreeVector xN = G4ThreeVector(k*(x2.x()-x1.x())+x1.x(), k*(x2.y()-x1.y())+x1.y(), k*(x2.z()-x1.z())+x1.z());
//    cout << "Penghuaxing************************************************** " << endl;
//    cout << "Gointo another Normal Function !!" << endl;
//    cout << "Penghuaxing************************************************** " << endl;

    return xN-x0;
}
