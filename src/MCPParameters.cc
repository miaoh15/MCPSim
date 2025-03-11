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
//Brief Definition of MCPParameters.hh
//Modified by Miao Han, May 3rd, 2019

#include "MCPParameters.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"

#include "G4ThreeVector.hh"
#include <unistd.h>

#include "G4StateManager.hh"

#include "VariadicTable.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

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
    m_geometry_group = "Test"; // Do not set this parameter to "Command".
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
    m_source_type = "GPS"; // default is GUN, also can be set to "GPS"
    m_particle = "e-";
    m_energy = 100*eV;
    m_positionZ = -m_MCP_thickness/2;
    m_position = G4ThreeVector(0.25*mm, 0.1*mm, 3.14*mm);
    m_direction = G4ThreeVector(2, 5, 1);

    // Parameters for SEY

    /* General */
    m_LoverLambda = 0.;
    m_Ep = m_energy;

    /* Elastic reflected electron */
    m_ERSigma = 2.0;

    /* Rediffesed electron */
    m_RDq = 0.5;

    /* True secondary electron */
    m_TSRho = 2.5;
    m_TSKappa = 1.5;
    // Secondary Electron Yield Parameters
    // True Secondary Yield or Total Secondary Yield Function Parameters
    par_delta_ts = 2.40031;
    par_E_ts = 243.71029;
    par_s = 1.39341;
    // Elastic Secondary Yield Function Parameters
    par_E_e = 0;
    par_W = 60;
    par_p = 1.0;
    par_Pe = 0.50;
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


std::string MCPParameters::float2str(double value, int precision)
{
    std::ostringstream oss;
    oss << std::scientific << std::setprecision(precision) << value;
    return oss.str();
}
std::string MCPParameters::G4Vector2str(G4ThreeVector value, double the_unit, int precision)
{
    std::ostringstream oss;
    oss << "{ " 
        << std::scientific << std::setprecision(precision) << value.getX()/the_unit << ", "
        << std::scientific << std::setprecision(precision) << value.getY()/the_unit << ", "
        << std::scientific << std::setprecision(precision) << value.getZ()/the_unit
        << " }";
    return oss.str();
}

std::string MCPParameters::bool2str(bool value)
{
    return value? "true" : "false";
}


void MCPParameters::PrintTableFormat()
{
    VariadicTable<std::string, std::string, std::string> vt({"Parameter", "Value", "Unit"}, 30);
    vt.addRow("Model for Dev", "Hello", "");
    vt.addRow("Zoom Value",std::to_string(m_zoom_in) , "None");
    vt.addRow("MCP Thickness", float2str(m_MCP_thickness/mm), "mm");
    vt.addRow("MCP Radius", float2str(m_MCP_radius/mm), "mm");
    vt.addRow("Hole Radius", float2str(m_hole_radius/um), "um");
    vt.addRow("Hole Rotate", float2str(m_hole_rotate/degree), "degree");
    vt.addRow("Electrode Thickness", float2str(m_electrode_thickness/um), "um");
    vt.addRow("Electrode Depth in Hole", float2str(m_electrode_depth_in_hole/um), "um");
    vt.addRow("Electrode Thick in Hole", float2str(m_electrode_thick_in_hole/nm), "nm");
    vt.addRow("Distance Hole", float2str(m_distance_hole/um), "um");
    vt.addRow("Angle Hole", float2str(m_angle_hole/degree), "degree");
    // vt.addRow("pRtor", std::to_string(m_pRtor/m_zoom_in), "mm");
    // vt.addRow("Torus Center X", std::to_string(m_torus_center_x/m_zoom_in), "mm");
    // vt.addRow("Detector Thick", std::to_string(m_detector_thick/m_zoom_in), "mm");
    vt.addRow("World Length", float2str(m_world_length/mm), "mm");
    vt.addRow("World Radius", float2str(m_world_radius/mm), "mm");
    vt.addRow("Electric Field",bool2str(m_ElectricField), "None");
    vt.addRow("Field Type", m_FieldType, "None");
    vt.addRow("Field Map", m_FieldMap, "None");
    vt.addRow("Voltage", float2str(m_Voltage/volt), "V");
    vt.addRow("Strength", float2str(m_Strength/(volt/m)), "V/m");
    // vt.addRow("Space Charge", std::to_string(m_SpaceCharge), "");
    vt.addRow("EM Process", bool2str(m_EMProcess), "");
    vt.addRow("EM Option", std::to_string(m_EMOption), "");
    vt.addRow("Particle", m_particle, "");
    vt.addRow("Energy", float2str(m_energy/keV), "keV");
    vt.addRow("Position Z", float2str(m_positionZ/mm), "mm");
    vt.addRow("Particle Gun Position", G4Vector2str(G4ThreeVector(m_position), mm, 3), "mm");
    vt.addRow("Particle Gun Direction", G4Vector2str(G4ThreeVector(m_direction.unit()), 1, 3), "None");
    // gun positin
    // gun firection
    vt.addRow("Max Tracks", std::to_string(m_MaxTracks), "");
    vt.addRow("Verbose", std::to_string(Verbose), "");
    vt.addRow("Messenger Verbose", bool2str(MessengerVerbose), "");
    vt.print(std::cout);
}

// void MCPParameters::SetSpaceCharge(bool spaceCharge){
//     m_SpaceCharge = (bool)spaceCharge;
// }

// void MCPParameters::SetMcpThinckness(double thickness)
// {
//     m_MCP_thickness = thickness;
//     m_positionZ = -m_MCP_thickness/2;
// }


MCPParameters* MCPParameters::GetParameters(){
    if(!fParameters){
        fParameters = new MCPParameters();
    }
    return fParameters;
}
