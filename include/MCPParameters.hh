//file MCPParameters.hh
//Modified by Miao Han, May 3rd, 2019

#ifndef MCPParameters_h
#define MCPParameters_h 1

#include "globals.hh"
#include "MCPParametersMessenger.hh"

using namespace std;

class MCPParameters
{
    public:

    MCPParameters();
    ~MCPParameters();

    static MCPParameters* GetParameters();

    //常用的几个变量使用Message来进行设定
    void SetZoomValue(double zoom);
    void SetMcpThinckness(double thinckness);
    void SetVoltage(double voltage);
    void SetFieldStrength(double strength);
    void SetSpaceCharge(bool spaceCharge);
    void SetMaxTrackNum(double maxtrack);

    //Messenger
    MCPParametersMessenger* TheMessenger;

    // Geometry

    /* Global Control */
    G4bool m_model_for_dev;
    G4double m_zoom_in;

    /* Geometry */
    G4double m_MCP_thickness;
    G4double m_MCP_radius;
    G4double m_hole_radius;
    G4double m_hole_rotate; //Unit: degree
    G4double m_electrode_thickness;
    G4double m_electrode_depth_in_hole;
    G4double m_electrode_thick_in_hole;
    G4double m_distance_hole;
    G4double m_angle_hole;

    //**************************************************
    //CurveChannel Parameters
    //**************************************************
    G4double m_pRtor;
    G4double m_torus_center_x;

    /* Detector */
    G4double m_detector_thick;

    /* World */
    G4double m_world_length;
    G4double m_world_radius;

    /* Electric Field */
    G4bool   m_ElectricField;
    G4String m_FieldType;
    G4String m_FieldMap;
    G4double m_Voltage;
    G4double m_Strength;
    G4bool   m_SpaceCharge;

    // Physics
    G4bool m_EMProcess;
    G4int m_EMOption;

    // Particle Gun
    G4String m_particle;
    G4double m_energy;
    G4double m_positionZ;

    // Parameters for SEY

    /* General */
    G4double m_LoverLambda;
    G4double m_Ep;

    /* Elastic reflected electron */
    G4double m_ERSigma;

    /* Rediffesed electron */
    G4double m_RDq;

    /* True secondary electron */
    G4double m_TSRho;
    G4double m_TSKappa;

    // Secondary Electron Yield Parameters
    // True Secondary Yield Function Parameters
    G4double par_delta_ts;
    G4double par_E_ts;
    G4double par_s;
    G4double par_t1, par_t2, par_t3, par_t4;
    // Elastic Secondary Electron Yield Parameters
    G4double par_E_e;
    G4double par_W;
    G4double par_p;
    G4double par_Pe;
    G4double par_Pe_inf;
    // Rediff Secondary Electron Yield Parameters
    G4double par_E_r;
    G4double par_r;
    G4double par_P_r;

    // sigmoid function parameters
    G4double sigmoid_par1, sigmoid_par2, sigmoid_par3, sigmoid_par4, sigmoid_par5;

    // Saturate read file path
    G4String saturate_file;


    // Parameters for polar distribution
    G4double m_c;

    // Simulation Settings
    G4int m_MaxTracks;

    // Verbose level
    G4int Verbose;
    G4bool MessengerVerbose;

    // Yield file
    G4String ERYield;
    G4String RDYield;
    G4String TSYield;

    private:

    static MCPParameters* fParameters;
};

#endif