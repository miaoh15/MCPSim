//Brief Definition of MCPParameters.hh
//Modified by Miao Han, May 3rd, 2019

#include "MCPParameters.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"

#include "G4ThreeVector.hh"
#include <unistd.h>

MCPParameters* MCPParameters::fParameters = 0;

MCPParameters::MCPParameters()
{
    fParameters = this;
    // Geometry

    /* Geometry */
    m_MCP_thickness = 0.38*mm;
    m_MCP_radius = 3e-2*mm;
    m_hole_radius = 4.5e-3*mm;
    m_hole_length = 1*mm;
    m_hole_rotate = 6.; //Unit: degree

    /* World */
    m_world_length = 1.*mm;
    m_world_radius = 0.1*mm;

    /* Electric Field */
    m_ElectricField = true;
    m_FieldType = "Uniform"; //Uniform - Uniform field; Map - Real field
    m_FieldMap = "";
    m_Strength = 800/0.38*(volt/mm);

    // Physics
    m_EMProcess = true;
    m_EMOption = -1;

    // Particle Gun
    m_particle = "e-";
    m_energy = 100*eV;
    m_positionZ = -m_MCP_thickness/2;

    // Parameters for SEY

    /* General */
    m_LoverLambda = 1.;
    m_Ep = m_energy;

    /* Elastic reflected electron */
    m_ERSigma = 2.0;

    /* Rediffesed electron */
    m_RDq = 0.5;

    /* True secondary electron */
    m_TSRho = 2.;
    m_TSKappa = 3.;

    // Parameters for polar distribution
    m_c = 1.;

    // Simulation Settings
    m_MaxTracks = 5000;

    // Verbose level
    Verbose = 0; // 0-No 1-Run 2-Event 3-Track 4-Step

    char current_path[255];
    if(!getcwd(current_path, 255)) cout<<"Fatal: Current path cannot access properly !"<<endl;
    string path = current_path;
    path = path+"/";

    // Yield file
    ERYield = path+"data/SEY/Elastic.txt";
    RDYield = path+"data/SEY/Rediff.txt";
    TSYield = path+"data/SEY/True.txt";
}

MCPParameters::~MCPParameters(){
    delete fParameters;
}

MCPParameters* MCPParameters::GetParameters(){
    if(!fParameters){
        fParameters = new MCPParameters();
    }
    return fParameters;
}
