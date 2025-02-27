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
/// \file MCPDetectorConstruction.hh
/// \brief Definition of the MCPDetectorConstruction class

#ifndef MCPDetectorConstruction_h
#define MCPDetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "G4ThreeVector.hh"
#include "globals.hh"

class G4VPhysicalVolume;
class G4LogicalVolume;
class G4MagInt_Driver;
class G4ChordFinder;
class MCPParameters;
class TestGeo;
class MCPGeoListManager;
class PMTGeo;
class MCPDetectorMessenger;

/// Detector construction class to define materials and geometry.

class MCPDetectorConstruction : public G4VUserDetectorConstruction
{
	public:
		MCPDetectorConstruction();
		virtual ~MCPDetectorConstruction();

		virtual G4VPhysicalVolume* Construct();
		void UpdateGeometry(MCPGeoListManager* geo_manager = nullptr);
		virtual void ConstructSDandField();
		G4ThreeVector AxisDirection;
	
	private:
		MCPParameters* parameters;

		bool NeedReConstruct;

		TestGeo*  det;
		PMTGeo* pmt;

		MCPGeoListManager* geo_manager;
		MCPDetectorMessenger* fmessenger;


};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif

