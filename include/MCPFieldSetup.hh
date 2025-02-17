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
/// \file field/field03/include/F03FieldSetup.hh
/// \brief Definition of the F03FieldSetup class
//
//
//
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#ifndef MCPFieldSetup_h
#define MCPFieldSetup_h 1

#include "G4MagneticField.hh"
#include "G4ElectricField.hh"
#include "G4ElectricField.hh"
#include "G4UniformMagField.hh"
#include "G4UniformElectricField.hh"
#include "G4EqMagElectricField.hh"
#include "G4IntegrationDriver.hh"
#include "G4SystemOfUnits.hh"
#include "MCPFieldMessenger.hh"

class G4FieldManager;
class G4ChordFinder;
class G4Mag_UsualEqRhs;
class G4MagIntegratorStepper;

///  A class for setting up the Magnetic Field
///
///  It also creates the necessary classes to control accuracy of propagation.
///  In this example
///    - There is a global field for most of the setup;
///    - A local field overides it for some volume(s) and it assumed to be
///      uniform.

class MCPFieldSetup
{
public:
  MCPFieldSetup(bool globalField = false);           //  A zero field
  virtual ~MCPFieldSetup();

  void SetStepperType( G4int i ) { fStepperType = i; }

  void CreateSteppers();

  void SetMinStep(G4double s) { fMinStep = s; }

  void SetFieldValue(G4ThreeVector fieldVector);
  void SetFieldZValue(G4double      fieldValue);
  void SetLocalFieldValue(G4ThreeVector fieldVector);
  void SetFieldTunableParameters(G4double deltaChordLength = 1e-5 * mm, 
                                 G4double deltaOneStep = 1e-4 * mm, 
                                 G4double epsilonMin = 1e-5 * mm, 
                                 G4double epsilonMax = 1e-3 * mm, 
                                 G4double deltaIntersection = 1e-4 * mm);
  inline G4ThreeVector GetGlobalFieldValue() const { return GetConstantFieldValue(fElectricField); }
  inline G4ThreeVector GetLocalFieldValue() const { return GetConstantFieldValue(fLocalElectricField); }
  inline G4ElectricField* GetGlobalField() const { return fElectricField; }
  inline G4ElectricField* GetLocalField() const { return fLocalElectricField; }

  void UpdateField();

  G4FieldManager* GetLocalFieldManager() { return fLocalFieldManager;}

protected:

  // Find the global Field Manager
  G4FieldManager*         GetGlobalFieldManager() ;
  G4ThreeVector           GetConstantFieldValue(G4ElectricField* electricField) const;

  G4FieldManager*         fFieldManager;
  G4FieldManager*         fLocalFieldManager;
  G4ChordFinder*          fChordFinder;
  G4ChordFinder*          fLocalChordFinder;
  G4EqMagElectricField*       fEquation;
  G4EqMagElectricField*       fLocalEquation;
  G4ElectricField*        fElectricField;
  G4ElectricField*        fLocalElectricField;



  G4MagIntegratorStepper* fStepper;
  G4MagIntegratorStepper* fLocalStepper;
  G4int                   fStepperType;

  // some tunable parameters
  G4double fDeltaChordLength;
  G4double fDeltaOneStep;
  G4double fEpsilonMin;
  G4double fEpsilonMax;
  G4double fDeltaIntersection;

  MCPFieldMessenger*      fMessenger;



  G4double                fMinStep;

  G4bool                  fGlobalField;
};

#endif
