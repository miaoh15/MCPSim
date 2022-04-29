#include "MCPSecEleSpectrum.hh"
#include "MCPDetectorConstruction.hh"
#include "MCPRandomSvc.hh"

using namespace std;

MCPSecEleSpectrum::MCPSecEleSpectrum(/*G4ParticleDefinition* particle*/)
{
    parameters = MCPParameters::GetParameters();

    ERSpectrum = new TF1("ERSpectrum", "TMath::Gaus(x, [0], [1])*(2/TMath::Erf([0]/(sqrt(2)*[1])))", 0, 10000);
    RDSpectrum = new TF1("RDSpectrum", "(([1]+1)*pow(x, [1]))/pow([0],[1]+1)", 0, 10000);
    TSSpectrum = new TF1("TSSpectrum", "pow(x, [0]-1)*exp(-x/[1])", 0, 10000);

    TSSpectrum->SetParameters(parameters->m_TSRho, parameters->m_TSKappa);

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

    ERSpectrum->SetParameters(energy, parameters->m_ERSigma);
    ERSpectrum->SetRange(energy-5.*parameters->m_ERSigma, energy);

    G4double SecEnergy = 11000.;

    while(SecEnergy > energy ){ 
        SecEnergy = ERSpectrum->GetRandom(random, nullptr);
        //SecEnergy = m_ERSpectrum->GetRandom();
    }

    return SecEnergy*CLHEP::eV;
}

G4double MCPSecEleSpectrum::GetSecEnergyRD(G4double ini_energy){

    G4double energy = ini_energy/CLHEP::eV;

    RDSpectrum->SetParameters(energy, parameters->m_RDq);
    RDSpectrum->SetRange(0, energy);

    G4double SecEnergy = 11000.;

    while(SecEnergy > energy){ 
        SecEnergy = RDSpectrum->GetRandom(random, nullptr);
        //SecEnergy = m_RDSpectrum->GetRandom(); 
    }

    return SecEnergy*CLHEP::eV;
}

G4double MCPSecEleSpectrum::GetSecEnergyTS(G4double ini_energy){

    G4double energy = ini_energy/CLHEP::eV;

    TSSpectrum->SetRange(0., 100.);

    G4double SecEnergy = 11000.;

    while(SecEnergy > energy){ 
        SecEnergy = TSSpectrum->GetRandom(random, nullptr);
        //SecEnergy = m_TSSpectrum->GetRandom(); 
    }

    return SecEnergy*CLHEP::eV;
}