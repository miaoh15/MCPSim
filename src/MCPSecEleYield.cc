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
#include "MCPSecEleYield.hh"
#include "MCPDetectorConstruction.hh"
#include "TMath.h"

using namespace std;

MCPSecEleYield::MCPSecEleYield(/*G4ParticleDefinition* particle*/)
{
    parameters = MCPParameters::GetParameters();

    if(1/*particle->GetParticleName()=="e-"*/){
        ifstream ER(parameters->ERYield);
        ifstream RD(parameters->RDYield);
        ifstream TS(parameters->TSYield);

        G4double tmp;

        m_EREnergy.clear();
        m_ERYield.clear();

        m_RDEnergy.clear();
        m_RDYield.clear();

        m_TSEnergy.clear();
        m_TSYield.clear();

        if(ER){
            int i = 0;
            while(!ER.eof()){
                ER >> tmp;
                if(i%2 == 0) m_EREnergy.push_back(tmp);
                else if(i%2 == 1) m_ERYield.push_back(tmp);
                else cout<<"Error in read ER yield !!!"<<endl;
                i++;
            }
        }

        if(RD){
            int i = 0;
            while(!RD.eof()){
                RD >> tmp;
                if(i%2 == 0) m_RDEnergy.push_back(tmp);
                else if(i%2 == 1) m_RDYield.push_back(tmp);
                else cout<<"Error in read RD yield !!!"<<endl;
                i++;
            }
        }

        if(TS){
            int i = 0;
            while(!TS.eof()){
                TS >> tmp;
                if(i%2 == 0) m_TSEnergy.push_back(tmp);
                else if(i%2 == 1) m_TSYield.push_back(tmp);
                else cout<<"Error in read TS yield !!!"<<endl;
                i++;
            }
        }

        // Create TSpline for eval
        double aEREnergy[1000];
        memcpy(aEREnergy, &m_EREnergy[0], m_EREnergy.size()*sizeof(m_EREnergy[0]));
        double aERYield[1000];
        memcpy(aERYield, &m_ERYield[0], m_ERYield.size()*sizeof(m_ERYield[0]));
        spERSEY = new TSpline3("spERSEY", aEREnergy, aERYield, m_EREnergy.size());

        double aRDEnergy[1000];
        memcpy(aRDEnergy, &m_RDEnergy[0], m_RDEnergy.size()*sizeof(m_RDEnergy[0]));
        double aRDYield[1000];
        memcpy(aRDYield, &m_RDYield[0], m_RDYield.size()*sizeof(m_RDYield[0]));
        spRDSEY = new TSpline3("spRDSEY", aRDEnergy, aRDYield, m_RDEnergy.size());

        double aTSEnergy[1000];
        memcpy(aTSEnergy, &m_TSEnergy[0], m_TSEnergy.size()*sizeof(m_TSEnergy[0]));
        double aTSYield[1000];
        memcpy(aTSYield, &m_TSYield[0], m_TSYield.size()*sizeof(m_TSYield[0]));
        spTSSEY = new TSpline3("spTSSEY", aTSEnergy, aTSYield, m_TSEnergy.size());
    }
    // Author: Penghuaxing
    // Date: 2022-08-21
    // Description: The Function of Secondary Electron Yield
    //              Reference to: 10.1103/PhysRevSTAB.5.124404
    TrueSecYieldNoAngle = new TF1("TrueSecNoAngle", TrueSecondNoAngle, 0, 15000, 3);
    TrueSecYieldNoAngle->SetParameters(parameters->par_delta_ts, parameters->par_E_ts, parameters->par_s);
    TrueSecYield = new TF1("TrueSec", TrueSecond, 0, 15000, 8);
    // t1 = 0.66, t2 = 0.8, t3 = 0.7, t4 = 1.0
    TrueSecYield->SetParameters(0, parameters->par_delta_ts, parameters->par_E_ts, parameters->par_s, 0.66, 0.8, 0.7, 1.0);

    FunElastic = new TF1("Elastic", Elastic, 0, 15000, 5);
    FunElastic->SetParameters(parameters->par_E_e, parameters->par_W, parameters->par_p, parameters->par_Pe, parameters->par_Pe_inf);
    FunRediff = new TF1("Rediff", Rediff, 0, 15000, 3);
    FunRediff->SetParameters(parameters->par_E_r, parameters->par_r, parameters->par_P_r);
}

MCPSecEleYield::~MCPSecEleYield(){}

G4double MCPSecEleYield::GetYieldER(G4double ini_energy){

    if(ini_energy<=0.) return 0.;
    if(ini_energy/CLHEP::eV>=1e4) return 0.;

    G4double energy = ini_energy/CLHEP::eV;

    /*G4double upper_limit = 0., lower_limit = 0., upper_yield = 0., lower_yield = 0.;
    G4double yield = 0.;

    for(long unsigned int i=0; i<m_EREnergy.size(); i++){
        lower_limit = m_EREnergy.at(i);
        upper_limit = m_EREnergy.at(i+1);
        if(!(lower_limit<energy && upper_limit>energy)) continue;
        else{
            lower_yield = m_ERYield.at(i);
            upper_yield = m_ERYield.at(i+1);

            break;
        }
    }*/

    //yield = exp(log(lower_yield)+(log(upper_yield)-log(lower_yield))*((energy-lower_limit)/(upper_limit-lower_limit)));
    //yield = (lower_yield+(upper_yield-lower_yield)*((energy-lower_limit)/(upper_limit-lower_limit)));

    //return yield;

    return spERSEY->Eval(energy);
}

G4double MCPSecEleYield::GetYieldRD(G4double ini_energy){

    if(ini_energy<=0.) return 0.;
    if(ini_energy/CLHEP::eV>=1e4) return 0.;

    G4double energy = ini_energy/CLHEP::eV;

    /*G4double upper_limit = 0., lower_limit = 0., upper_yield = 0., lower_yield = 0.;
    G4double yield = 0.;

    for(long unsigned int i=0; i<m_RDEnergy.size(); i++){
        lower_limit = m_RDEnergy.at(i);
        upper_limit = m_RDEnergy.at(i+1);
        if(!(lower_limit<energy && upper_limit>energy)) continue;
        else{
            lower_yield = m_RDYield.at(i);
            upper_yield = m_RDYield.at(i+1);

            break;
        }
    }*/

    //yield = exp(log(lower_yield)+(log(upper_yield)-log(lower_yield))*((energy-lower_limit)/(upper_limit-lower_limit)));
    //yield = (lower_yield+(upper_yield-lower_yield)*((energy-lower_limit)/(upper_limit-lower_limit)));

    //return yield;

    return spRDSEY->Eval(energy);
}

G4double MCPSecEleYield::GetYieldTS(G4double ini_energy){

    if(ini_energy<=0.) return 0.;
    if(ini_energy/CLHEP::eV>=1e4) return 0.;

    G4double energy = ini_energy/CLHEP::eV;

    /*G4double upper_limit = 0., lower_limit = 0., upper_yield = 0., lower_yield = 0.;
    G4double yield = 0.;

    for(long unsigned int i=0; i<m_TSEnergy.size(); i++){
        lower_limit = m_TSEnergy.at(i);
        upper_limit = m_TSEnergy.at(i+1);
        if(!(lower_limit<energy && upper_limit>energy)) continue;
        else{
            lower_yield = m_TSYield.at(i);
            upper_yield = m_TSYield.at(i+1);

            break;
        }
    }*/

    //yield = exp(log(lower_yield)+(log(upper_yield)-log(lower_yield))*((energy-lower_limit)/(upper_limit-lower_limit)));
    //yield = (lower_yield+(upper_yield-lower_yield)*((energy-lower_limit)/(upper_limit-lower_limit)));

    //return yield;

    return spTSSEY->Eval(energy);
}

G4double MCPSecEleYield::GetTotalInitYield(G4double energy){
    return GetYieldER(energy)+GetYieldRD(energy)+GetYieldTS(energy);
}

double MCPSecEleYield::TrueSecondNoAngle(double *x, double *par)
{
    /*
    1. \delta_{t s}\left(E_{0}, \theta_{0}\right)=\hat{\delta}\left(\theta_{0}\right) D\left[E_{0} / \hat{E}\left(\theta_{0}\right)\right]
    2. D(x)=\frac{s x}{s-1+x^{s}}
    3. \hat{\delta}\left(\theta_{0}\right)=\hat{\delta}_{t s}\left[1+t_{1}\left(1-\cos ^{t_{2}} \theta_{0}\right)\right] \\
    4. \hat{E}\left(\theta_{0}\right)=\hat{E}_{t s}\left[1+t_{3}\left(1-\cos ^{t_{4}} \theta_{0}\right)\right]
    */
    //
    // par[0] is \delta_{ts}
    // par[1] is E_{ts}
    // par[2] is s
    double xx = x[0];
    double term1 = xx / par[1];
    return par[0] * par[2] * term1 / (par[2] - 1 + TMath::Power(term1, par[2]));
}

double MCPSecEleYield::Delta_Theta(double x, double delta_ts, double t1, double t2)
{
    return delta_ts * (1 + t1 * (1-TMath::Power(TMath::Cos(x), t2)));
}

double MCPSecEleYield::E_Theta(double x, double E_ts, double t3, double t4)
{
    return E_ts * ( 1+ t3*(1-TMath::Power(TMath::Cos(x), t4)));
}

double MCPSecEleYield::TrueSecond(double *x, double *par)
{
    /*
    1. \delta_{t s}\left(E_{0}, \theta_{0}\right)=\hat{\delta}\left(\theta_{0}\right) D\left[E_{0} / \hat{E}\left(\theta_{0}\right)\right]
    2. D(x)=\frac{s x}{s-1+x^{s}}
    3. \hat{\delta}\left(\theta_{0}\right)=\hat{\delta}_{t s}\left[1+t_{1}\left(1-\cos ^{t_{2}} \theta_{0}\right)\right] \\
    4. \hat{E}\left(\theta_{0}\right)=\hat{E}_{t s}\left[1+t_{3}\left(1-\cos ^{t_{4}} \theta_{0}\right)\right]
    */
    // par[0] is theta
    // par[1] is delta_ts
    // par[2] is E_ts
    // par[3] is s
    // par[4] is t1
    // par[5] is t2
    // par[6] is t3
    // par[7] is t4
    double delta_max = Delta_Theta(par[0], par[1], par[4], par[5]);
    double E_max = E_Theta(par[0],par[2], par[6], par[7]);
    double xx = x[0];
    double term1 = xx / E_max;
    return delta_max * par[3] * term1 / (par[3] - 1 + TMath::Power(term1, par[3]));
}

double MCPSecEleYield::Elastic(double *x, double *par)
{
    /*
    \delta_{e}\left(E_{0}, 0\right)=P_{1, e}(\infty)+\left[\hat{P}_{1, e}-P_{1, e}(\infty)\right] e^{-\left(\left|E_{0}-\hat{E}_{e}\right| / W\right)^{p} / p}
     */
    // par[0] is E_e
    // par[1] is W
    // par[2] is p
    // par[3] is P_{1,e}
    // par[4] is P_{1,e}(\infty)
    double xx = x[0];
    double term1 = -TMath::Power(TMath::Abs(xx - par[0])/par[1], par[2]) / par[2];
    return par[4] + (par[3] - par[4]) * TMath::Exp(term1);
}

double MCPSecEleYield::Rediff(double *x, double *par)
{
    /*
     \delta_{r}\left(E_{0}, 0\right)=P_{1, r}(\infty)\left[1-e^{-\left(E_{0} / E_{r}\right)^{r}}\right]
     */
    // par[0] is E_r
    // par[1] is r
    // par[2] is P_r
    double xx = x[0];
    return par[2] * (1 - TMath::Exp(-TMath::Power(xx/par[0], par[1])));
}

G4double MCPSecEleYield::GetYieldER(G4double ini_energy, bool function)
{
    G4double energy = ini_energy/CLHEP::eV;
    return FunElastic->Eval(energy);
}

G4double MCPSecEleYield::GetYieldRD(G4double ini_energy, bool function)
{
    G4double energy = ini_energy/CLHEP::eV;
    return FunRediff->Eval(energy);
}

G4double MCPSecEleYield::GetYieldTS(G4double ini_energy, bool function)
{
    // 角度为0的时候二次电子产额曲线， 无角度参数
    G4double energy = ini_energy/CLHEP::eV;
    return TrueSecYieldNoAngle->Eval(energy);
}

G4double MCPSecEleYield::GetYieldTSWithAngle(G4double ini_energy, G4double theta)
{
    // 该函数是带有角度的参数的二次电子产额曲线
    G4double energy = ini_energy / CLHEP::eV;
    TrueSecYield->SetParameters(theta, parameters->par_delta_ts, parameters->par_E_ts, parameters->par_s,
                                parameters->par_t1, parameters->par_t2, parameters->par_t3, parameters->par_t4);
    return TrueSecYield->Eval(energy);
}

G4double MCPSecEleYield::GetYieldTSFromTotal(G4double ini_energy, G4bool function, double theta)
{
    //该函数是从总二次电子产额曲线中扣除弹性和非弹性成分得到的真二次电子产额
    G4double energy = ini_energy/CLHEP::eV;
//    G4double true_yield = TrueSecYieldNoAngle->Eval(energy) - FunRediff->Eval(energy) - FunElastic->Eval(energy);
    TrueSecYield->SetParameter(0, theta);
    G4double true_yield = TrueSecYield->Eval(energy) - FunRediff->Eval(energy) - FunElastic->Eval(energy);
    if(true_yield < 0)
        return 0.0001;
    else
        return true_yield;
}