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
//file MCPParameters.hh
//Modified by Miao Han, May 3rd, 2019

#ifndef MCPParameters_h
#define MCPParameters_h 1

#include "globals.hh"
#include "MCPParametersMessenger.hh"
#include "G4SystemOfUnits.hh"

using namespace std;

class MCPParameters
{
    public:

    MCPParameters();
    ~MCPParameters();

    static MCPParameters* GetParameters();

    // Set parameters value methods:
    //* Geometry Parameters *//
    /* Global Control */
    inline void SetZoomValue(double zoom) {m_zoom_in = zoom;}

    /* MCP Parameters */
    inline void SetMCPThinckness(double thinckness) {m_MCP_thickness = thinckness;}
    inline void SetMCPRadius(double radius) {m_MCP_radius = radius;}
    inline void SetHoleRadius(double radius) {m_hole_radius = radius;}
    inline void SetHoleRotate(double rotate) {m_hole_rotate = rotate;}
    inline void SetElectrodeThickness(double thickness) {m_electrode_thickness = thickness;}
    inline void SetElectrodeDepthInHole(double depth) {m_electrode_depth_in_hole = depth;}
    inline void SetElectrodeThickInHole(double thick) {m_electrode_thick_in_hole = thick;}
    inline void SetDistanceHole(double distance) {m_distance_hole = distance;}
    inline void SetAngleHole(double angle) {m_angle_hole = angle;}
	inline void SetTorusRadius(double radius) {m_pRtor = radius; m_torus_center_x = sqrt(m_pRtor*m_pRtor-m_MCP_thickness*m_MCP_thickness/4.0);}
    /* World Parameters */
    inline void SetWorldLength(double length) {m_world_length = length;}
    inline void SetWorldRadius(double radius) {m_world_radius = radius;}

    //* Electric Field *//
    inline void SetElectricField(bool electricField) {m_ElectricField - electricField;}
    inline void SetFieldType(G4String fieldType) {m_FieldType = fieldType;}
    inline void SetFieldMap(G4String fieldMap) {fieldMap = m_FieldMap;}
    inline void SetVoltage(double voltage) {
        m_Voltage = voltage;
        m_Strength = voltage/m_distance_hole;}
    inline void SetFieldStrength(double strength) {m_Strength = strength;}
    inline void SetElectricFieldDirection(G4ThreeVector direction) {m_EleDirection = direction;}

    //* Physics Select *//
    inline void SetEMProcess(bool emProcess) {m_EMProcess = emProcess;}
    inline void SetEMOption(G4int emOption) {m_EMOption = emOption;}

    //* Particle Gun *//
    inline void SetSourceType(G4String sourceType) {m_source_type = sourceType;}
    inline void SetParticle(G4String particle) {m_particle = particle;}
    inline void SetEnergy(double energy) {m_energy = energy;}
    inline void SetPosition(G4ThreeVector position) {m_position = position;}
    inline void SetPositionZ(double positionZ) {m_positionZ = positionZ;}
    inline void SetDirection(G4ThreeVector direction) {m_direction = direction;}
    // void SetPositionZ(double positionZ);

    //* Simulation Settings *//
    inline void SetMaxTracks(G4int maxTracks) {m_MaxTracks = maxTracks;}

    void PrintTableFormat();


    //Messenger
    MCPParametersMessenger* TheMessenger;

    // Geometry

    /* Global Control */
    G4bool m_model_for_dev;
    G4double m_zoom_in;

    /* Geometry */
    G4String m_geometry_group;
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
    G4bool          m_ElectricField;
    G4String        m_FieldType;
    G4String        m_FieldMap;
    G4double        m_Voltage;
    G4double        m_Strength;
    G4ThreeVector   m_EleDirection;
    G4bool          m_SpaceCharge;

    // Physics
    G4bool m_EMProcess;
    G4int m_EMOption;

    // Particle Gun
    G4String m_source_type;
    G4String m_particle;
    G4double m_energy;
    G4ThreeVector m_position;
    G4ThreeVector m_direction;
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

    // Some tools static member functions
    static std::string float2str(double value, int precision = 2);
    static std::string G4Vector2str(G4ThreeVector value, double the_unit = mm, int precision = 3);
    static std::string bool2str(bool value);

    private:

    static MCPParameters* fParameters;
};

#endif
