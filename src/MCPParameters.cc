//Brief Definition of MCPParameters.hh
//Modified by Miao Han, May 3rd, 2019

#include "MCPParameters.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"

#include "G4ThreeVector.hh"
#include <unistd.h>

#include "G4StateManager.hh"

MCPParameters* MCPParameters::fParameters = 0;

MCPParameters::MCPParameters()
{
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
	G4cout << "MCPParameter Initilize" << G4endl; 
	auto state = G4StateManager::GetStateManager();
	G4cout << "state: " << state->GetCurrentState() << G4endl;
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
    fParameters = this;
    //Messenger
    TheMessenger = new ParametersMessenger(this);

    // Geometry

    /* Global Control */
    m_model_for_dev = false;
    m_zoom_in = 1.;


    /* Geometry */
    m_MCP_thickness = 0.36*mm*m_zoom_in;
    m_MCP_radius = 5e-2*mm*m_zoom_in;
    m_hole_radius = 3.*um*m_zoom_in;
    m_hole_length = 1.*mm*m_zoom_in;
    m_hole_rotate = 5.5; //Unit: degree
    m_electrode_thickness = 200*nm*m_zoom_in;
    m_electrode_depth_in_hole = 3*um*m_zoom_in;
    m_electrode_thick_in_hole = 200*nm*m_zoom_in;
    m_distance_hole = 8*um*m_zoom_in;
    m_angle_hole = 60.;

    /* Detector */
    m_detector_thick = 0.01*mm*m_zoom_in;

    /* World */
    m_world_length = 1.*mm*m_zoom_in;
    m_world_radius = 0.1*mm*m_zoom_in;

    /* Electric Field */
    m_ElectricField = true;
    m_FieldType = "Uniform"; //Uniform - Uniform field; Map - Real field
    m_FieldMap = "";
    // m_Strength = 800/0.48*(volt/mm);
    m_Strength = 100*(volt/m);
    // m_Strength /= m_zoom_in;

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
    m_MaxTracks = 1000;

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
    delete TheMessenger;
}

void MCPParameters::SetZoomValue(double zoom)
{
    m_zoom_in = zoom;
}

void MCPParameters::SetFieldStrength(double field)
{
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
    G4cout << "Set filed value: " << field / (volt/m) << "V/m" << G4endl;
	auto state = G4StateManager::GetStateManager();
	G4cout << "state: " << state->GetCurrentState() << G4endl;
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
    m_Strength = field;
}

void MCPParameters::SetMcpThinckness(double thickness)
{
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
    G4cout << "Set thickness: " << thickness / mm << "mm" << G4endl;
	auto state = G4StateManager::GetStateManager();
	G4cout << "state: " << state->GetCurrentState() << G4endl;
	G4cout << "//////////////////////////////////////////////////////////////////////" << G4endl;
    m_MCP_thickness = thickness;
}

void MCPParameters::SetMaxTrackNum(double maxtrack)
{
    m_MaxTracks = maxtrack;
}

MCPParameters* MCPParameters::GetParameters(){
    if(!fParameters){
        fParameters = new MCPParameters();
    }
    return fParameters;
}
