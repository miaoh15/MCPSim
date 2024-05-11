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
    fParameters = this;
    //Messenger
    TheMessenger = new MCPParametersMessenger(this);

    // Geometry

    /* Global Control */
    m_model_for_dev = false;
    m_zoom_in = 1000.;


    /* Geometry */
    // hole diameter 10 um
    // length diameter ratio 100: 1
    m_MCP_thickness = 1.0 *mm*m_zoom_in;
    m_MCP_radius = 18e-2*mm*m_zoom_in;
    m_hole_radius = 17 *um*m_zoom_in;
    m_hole_rotate = 5.5; //Unit: degree
    m_electrode_thickness = 3*um*m_zoom_in;
    m_electrode_depth_in_hole = 3*um*m_zoom_in;
    m_electrode_thick_in_hole = 200*nm*m_zoom_in;
//    m_distance_hole = 12.5*um*m_zoom_in;
    m_distance_hole = 3.0 * m_hole_radius;
    m_angle_hole = 60.;

    //**************************************************
    // Curve Channel Parameters
    //**************************************************
    m_pRtor = 1.5 * mm * m_zoom_in;
    m_torus_center_x = sqrt(m_pRtor*m_pRtor-m_MCP_thickness*m_MCP_thickness/4.0);



    /* Detector */
    m_detector_thick = 0.01*mm*m_zoom_in;

    /* World */
//    m_world_length = 1.*mm*m_zoom_in;
//    m_world_radius = 0.1*mm*m_zoom_in;
    m_world_length = 1.5 * (m_MCP_thickness+m_electrode_thickness+m_detector_thick)*m_zoom_in;
    m_world_radius = 1.5 * (m_MCP_radius) *m_zoom_in;

    /* Electric Field */
    m_ElectricField = true;
    m_FieldType = "Uniform"; //Uniform - Uniform field; Map - Real field; Curve - Curve field
    m_FieldMap = "/home/zwei/geant4/mcp_simulation/build/DynodeEleField.root";
    m_Voltage = 300*volt;
    // m_Strength = 800/0.48*(volt/mm);
    m_Strength = m_Voltage/m_MCP_thickness;
    // m_Strength /= m_zoom_in;
    m_SpaceCharge = false;

    // Physics
    m_EMProcess = true;
    m_EMOption = -1;

    // Particle Gun
    m_particle = "e-";
    m_energy = 100*eV;
    m_positionZ = -m_MCP_thickness/2;

    // Parameters for SEY

    /* General */
    m_LoverLambda = 0.;
    m_Ep = m_energy;

    /* Elastic reflected electron */
    m_ERSigma = 2.0;

    /* Rediffesed electron */
    m_RDq = 0.5;

    /* True secondary electron */
//    m_TSRho = 5.0/3.0;
    m_TSRho = 2.5;
    m_TSKappa = 1.5;
    // Secondary Electron Yield Parameters
    // True Secondary Yield or Total Secondary Yield Function Parameters
    par_delta_ts = 2.40031;
    par_E_ts = 243.71029;
    par_s = 1.39341;
//    par_s = 1.35;
//    par_delta_ts = 2.18347;
//    par_E_ts = 257.64276;
//    par_s = 1.45970;
    // Elastic Secondary Yield Function Parameters
    par_E_e = 0;
//    par_W = 60.86;
    par_W = 60;
    par_p = 1.0;
    par_Pe = 0.50;
//    par_Pe = 0.25;
    par_Pe_inf = 0.02;
    // Rediff Secondary Yield Function Parameters
    par_E_r = 0.041;
    par_r = 0.104;
    par_P_r = 0.2;

    // sigmoid function parameters
    sigmoid_par1 = 1.0;
    sigmoid_par2 = 1.0;
    sigmoid_par3 = 1.614;
    sigmoid_par4 = 0.519;
    sigmoid_par5 = 12.747;
    // Vn = 1.5 parameters below
    // 700V a: 1.000    b: 1.000   c: 5.848   d: 0.128   e:  7.279
    // 800V a: 1.000    b: 1.000   c: 2.565   d: 0.322   e:  8.503
    // 900V a: 1.000    b: 1.000   c: 1.950   d: 0.435   e:  10.047
    // 1000V a: 1.000    b: 1.000   c: 1.730   d: 0.489   e:  11.464
    // 1100V a: 1.000    b: 1.000   c: 1.614   d: 0.519   e:  12.747
    // Vn = 0.36 parameters below
    // 700V 1714331.203 V/m
    // 800V 1940609.479 V/m
    // 900V 2167371.684 V/m
    // 1000V 2398058.492 V/m
    // 1100V 2631329.893 V/m
    // Parameters for saturate file
    saturate_file = "/home/zwei/Documents/experment/900V_saturate.txt";

    // Parameters for polar distribution
    m_c = 1.;

    // Simulation Settings
    m_MaxTracks = -1;

    // Verbose level
    Verbose = 0; // 0-No 1-Run 2-Event 3-Track 4-Step
    MessengerVerbose = true;    //显示messenger的设定结果是否起作用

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

void MCPParameters::SetVoltage(double voltage)
{
    m_Voltage = voltage;
    m_Strength = voltage/m_MCP_thickness;
}
void MCPParameters::SetFieldStrength(double strength)
{
    m_Strength = strength;
}

void MCPParameters::SetSpaceCharge(bool spaceCharge){
    m_SpaceCharge = (bool)spaceCharge;
}

void MCPParameters::SetMcpThinckness(double thickness)
{
    m_MCP_thickness = thickness;
    m_positionZ = -m_MCP_thickness/2;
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
