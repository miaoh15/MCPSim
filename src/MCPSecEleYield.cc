#include "MCPSecEleYield.hh"
#include "MCPDetectorConstruction.hh"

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
