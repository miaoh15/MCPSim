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
#include "MCPSecEleSpectrum.hh"
#include "MCPDetectorConstruction.hh"
#include "MCPRandomSvc.hh"

#include <boost/math/special_functions/gamma.hpp>

using namespace std;

MCPSecEleSpectrum::MCPSecEleSpectrum(/*G4ParticleDefinition* particle*/)
{
    parameters = MCPParameters::GetParameters();

    Sample_ERSpectrum = new TF1("Sample_ERSpectrum", sample_scatter, 0, 10000, 2);
    Sample_RDSpectrum = new TF1("Sample_RDSpectrum", sample_inscatter, 0, 10000, 2);
    Sample_TSSpectrum = new TF1("Sample_TSSpectrum", sample_true_secondary, 0, 10000, 2);

    CDF_ERSpectrum = new TF1("CDF_ERSpectrum", CDF_scatter, 0, 10000, 2);
    CDF_RDSpectrum = new TF1("CDF_RDSpectrum", CDF_inscatter, 0, 10000, 2);
    CDF_TSSpectrum = new TF1("CDF_TSSpectrum", CDF_true_secondary, 0, 10000, 2);

    Sample_TSSpectrum->SetParameters(parameters->m_TSRho, parameters->m_TSKappa);
    CDF_TSSpectrum->SetParameters(parameters->m_TSRho, parameters->m_TSKappa);

    random = MCPRandomSvc::GetRandomSvc()->GetRandomROOT();

    //if(1/*particle->GetParticleName()=="e-"*/){
    /*    ifstream ER("/home/miaomiao/work/MCP_Simulation/data/PDF/Elastic.txt");
        ifstream RD("/home/miaomiao/work/MCP_Simulation/data/PDF/Rediff.txt");
        ifstream TS("/home/miaomiao/work/MCP_Simulation/data/PDF/True.txt");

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
                else cout<<"Error in read ER Spectrum !!!";
                i++;
            }
        }

        if(RD){
            int i = 0;
            while(!RD.eof()){
                RD >> tmp;
                if(i%2 == 0) m_RDEnergy.push_back(tmp);
                else if(i%2 == 1) m_RDYield.push_back(tmp);
                else cout<<"Error in read RD Spectrum !!!";
                i++;
            }
        }

        if(TS){
            int i = 0;
            while(!TS.eof()){
                TS >> tmp;
                if(i%2 == 0) m_TSEnergy.push_back(tmp);
                else if(i%2 == 1) m_TSYield.push_back(tmp);
                else cout<<"Error in read TS Spectrum !!!";
                i++;
            }
        }
    }

    m_ERSpectrum = new TH1D("ERSpectrum","ERSpectrum", 1000, 0., 100.);
    m_RDSpectrum = new TH1D("RDSpectrum","RDSpectrum", 1000, 0., 100.);
    m_TSSpectrum = new TH1D("TSSpectrum","TSSpectrum", 1000, 0., 100.);

    for(int i=0; i<m_EREnergy.size(); i++){ m_ERSpectrum->Fill(m_EREnergy.at(i), m_ERYield.at(i)); }
    for(int i=0; i<m_RDEnergy.size(); i++){ m_RDSpectrum->Fill(m_RDEnergy.at(i), m_RDYield.at(i)); }
    for(int i=0; i<m_TSEnergy.size(); i++){ m_TSSpectrum->Fill(m_TSEnergy.at(i), m_TSYield.at(i)); }*/

}

MCPSecEleSpectrum::~MCPSecEleSpectrum(){}

G4double MCPSecEleSpectrum::GetSecEnergyER(G4double ini_energy){

    G4double energy = ini_energy/CLHEP::eV;
    Sample_ERSpectrum->SetParameters(energy, parameters->m_ERSigma);
    CDF_ERSpectrum->SetParameters(energy, parameters->m_ERSigma);

    G4double SecEnergy = 11000.;

    while(SecEnergy > energy )
    {
        double rr = random->Uniform();
        SecEnergy = Sample_ERSpectrum->Eval(rr * CDF_ERSpectrum->Eval(energy));
    }
    return SecEnergy*CLHEP::eV;
}

G4double MCPSecEleSpectrum::GetSecEnergyRD(G4double ini_energy){

    G4double energy = ini_energy/CLHEP::eV;
    Sample_RDSpectrum->SetParameters(energy, parameters->m_RDq);
    CDF_RDSpectrum->SetParameters(energy, parameters->m_RDq);

    G4double SecEnergy = 11000.;

    while(SecEnergy > energy)
    {
        double rr = random->Uniform();
        SecEnergy = Sample_RDSpectrum->Eval(rr * CDF_RDSpectrum->Eval(energy));
    }

    return SecEnergy*CLHEP::eV;
}

G4double MCPSecEleSpectrum::GetSecEnergyTS(G4double ini_energy){

    G4double energy = ini_energy/CLHEP::eV;

    G4double SecEnergy = 11000.;

    while(SecEnergy > energy)
    {
        double rr = random->Uniform();
        SecEnergy = Sample_TSSpectrum->Eval(rr * CDF_TSSpectrum->Eval(energy));
    }
    return SecEnergy*CLHEP::eV;
}


// 抽样函数
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
double MCPSecEleSpectrum::CDF_scatter(double * x, double * par)
{
    // par[0] is E_p
    // par[1] is sigma_e
    double xx = x[0];
    double term1 = 1.0 / TMath::Erf(par[0] / sqrt(2) * par[1]);
    double term2 = 1 + TMath::Erf((xx - par[0])/(sqrt(2) * par[1]));
    return term1 * term2;
}

double MCPSecEleSpectrum::sample_scatter(double* x, double* par)
{
    // par[0] is E_p
    // par[1] is sigma_e
    double xx = x[0];
    double term1 = xx * TMath::Erf(par[0] / (sqrt(2) * par[1])) - 1;
    return sqrt(2) * par[1] * TMath::ErfInverse(term1) + par[0];
}

double  MCPSecEleSpectrum::CDF_inscatter(double * x, double * par)
{
    // par[0] is E_p
    // par[1] is q
    double xx = x[0];
    double term1 = 1.0 / pow(par[0], par[1] + 1);
    double term2 = pow(xx, par[1] + 1);
    return term1 * term2;
}

double  MCPSecEleSpectrum::sample_inscatter(double* x, double* par)
{
    // par[0] is E_p
    // par[1] is q
    double xx = x[0];
    double term1 = pow(par[0], par[1] + 1) * xx;
    return pow(term1, 1.0 / (1 + par[1]));
}

double  MCPSecEleSpectrum::CDF_true_secondary(double * x, double * par)
{
    // par[0] is rho;
    // par[1] is kappa
    double xx = x[0];
    double term1 = pow(par[1], par[0]);
    double term2 = boost::math::tgamma_lower(par[0], xx / par[1]);
    return term1 * term2;
}

double  MCPSecEleSpectrum::sample_true_secondary(double * x, double * par)
{
    // par[0] is rho;
    // par[1] is kappa
    double xx = x[0];
    double var = xx / (pow(par[1], par[0]) * boost::math::tgamma(par[0]));
    return par[1] * boost::math::gamma_p_inv(par[0], var);
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////抽样函数/////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
