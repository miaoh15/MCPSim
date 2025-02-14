//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
/// \file field/field03/src/MCPFieldSetup.cc
/// \brief Implementation of the MCPFieldSetup class
//
//
//
//
//   Field Setup class implementation.
//
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "MCPFieldSetup.hh"

#include "G4MagneticField.hh"
#include "G4UniformMagField.hh"
#include "G4UniformElectricField.hh"
#include "G4FieldManager.hh"
#include "G4TransportationManager.hh"
#include "G4Mag_UsualEqRhs.hh"
#include "G4MagIntegratorStepper.hh"
#include "G4ChordFinder.hh"

#include "G4ExplicitEuler.hh"
#include "G4ImplicitEuler.hh"
#include "G4SimpleRunge.hh"
#include "G4SimpleHeum.hh"
#include "G4ClassicalRK4.hh"
#include "G4HelixExplicitEuler.hh"
#include "G4HelixImplicitEuler.hh"
#include "G4HelixSimpleRunge.hh"
#include "G4CashKarpRKF45.hh"
#include "G4RKG3_Stepper.hh"

#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"

#include "G4DormandPrince745.hh"
#include "G4BogackiShampine45.hh"
#include "G4BogackiShampine23.hh"
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPFieldSetup::MCPFieldSetup(bool globalField)
 : fFieldManager(0),
   fLocalFieldManager(0),
   fChordFinder(0),
   fLocalChordFinder(0),
   fEquation(0),
   fLocalEquation(0),
   fElectricField(0),
   fLocalElectricField(0),
   fStepper(0),
   fLocalStepper(0),
   fMessenger(0)
{
  fMessenger = new MCPFieldMessenger(this);
  fElectricField = new G4UniformElectricField(G4ThreeVector(1.0 * volt/cm, 0.0, 0.0));
  fLocalElectricField = new G4UniformElectricField(G4ThreeVector(1.0* volt/cm, 0.0, 0.0));

  fEquation = new G4EqMagElectricField(fElectricField);
  fLocalEquation = new G4EqMagElectricField(fLocalElectricField);
 
  fMinStep     = 0.25*mm ; // minimal step of 1 mm is default
  fStepperType = 0 ;       // G4DormandPrince745 is default stepper
  fGlobalField = globalField;
  fStepper = new G4DormandPrince745(fEquation);
  fLocalStepper = new G4DormandPrince745(fLocalEquation);

  fFieldManager = GetGlobalFieldManager();

  fLocalFieldManager = new G4FieldManager();

  UpdateField();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPFieldSetup::~MCPFieldSetup()
{
  delete fMessenger;
  delete fElectricField;
  delete fLocalElectricField;
  delete fChordFinder;
  delete fStepper;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPFieldSetup::UpdateField()
{
  // It must be possible to call 'again' - e.g. to choose an alternative stepper
  //   has been chosen, or in case other changes have been made.

  // 1. First clean up previous state.
  delete fChordFinder;
  fChordFinder= nullptr;
  delete fLocalChordFinder;
  fLocalChordFinder= nullptr;

  G4cout<<"MCPFieldSetup::UpdateField> The minimal step is equal to "
        << fMinStep/mm <<" mm"<<G4endl;
  G4cout<<"                            Stepper Type chosen = " << fStepperType
        << G4endl;

  // 2. Create the steppers ( Note: this also deletes the previous ones. )
  CreateSteppers();


  // 3. Create the chord finder(s)
  // auto pIntgrateionDriver = new G4IntegrationDriver<G4DormandPrince745>(fMinStep, fStepper);
  // fStepper = new G4DormandPrince745(fEquation);
  auto pIntgrateionDriver = new G4IntegrationDriver<G4MagIntegratorStepper>(fMinStep, fStepper);
  auto pLocalIntgrateionDriver = new G4IntegrationDriver<G4MagIntegratorStepper>(fMinStep, fLocalStepper);
  fChordFinder = new G4ChordFinder(pIntgrateionDriver);
  fLocalChordFinder = new G4ChordFinder(pLocalIntgrateionDriver);

  // fFieldManager->SetChordFinder(fChordFinder);

  if(fGlobalField)
  {
    fFieldManager->SetChordFinder(fChordFinder);
    fFieldManager->SetDetectorField(fElectricField);
  }
  fLocalFieldManager->SetChordFinder(fLocalChordFinder);
  // Test
  // std::cout << fFieldManager->GetChordFinder();

  // 4. Ensure that the field is updated (in Field manager & equation)
  fLocalFieldManager->SetDetectorField(fLocalElectricField);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPFieldSetup::CreateSteppers()
{
  delete fStepper;
  fStepper= nullptr;

  delete fLocalStepper; 
  fLocalStepper= nullptr;

  switch ( fStepperType )
  {
    case 0:
      fStepper = new G4DormandPrince745( fEquation );
      fLocalStepper = new G4DormandPrince745( fLocalEquation );
      G4cout<<"G4RKG3_Stepper is called"<<G4endl;
      break;
    case 1:
      fStepper = new G4CashKarpRKF45( fEquation );
      fLocalStepper = new G4CashKarpRKF45( fLocalEquation );
      G4cout<<"G4CashKarpRKF45 is called"<<G4endl;
      break;
    case 2:
      fStepper = new G4BogackiShampine45( fEquation );
      fLocalStepper = new G4BogackiShampine45( fLocalEquation );
      G4cout<<"G4RKG3_Stepper is called"<<G4endl;
      break;
    // rougher stepper
    case 3:
      fStepper = new G4ClassicalRK4( fEquation );
      fLocalStepper = new G4ClassicalRK4( fLocalEquation );
      G4cout<<"G4ClassicalRK4 (default) is called"<<G4endl;
      break;
    case 4:
      fStepper = new G4BogackiShampine23( fEquation );
      fLocalStepper = new G4BogackiShampine23( fLocalEquation );
      G4cout<<"G4BogackiShampine23 is called"<<G4endl;
      break;
    case 5:
      fStepper = new G4SimpleRunge( fEquation );
      fLocalStepper = new G4SimpleRunge( fLocalEquation );
      G4cout<<"G4SimpleRunge is called"<<G4endl;
      break;
    case 6:
      fStepper = new G4SimpleHeum( fEquation );
      fLocalStepper = new G4SimpleHeum( fLocalEquation );
      G4cout<<"G4SimpleHeum is called"<<G4endl;
      break;
    case 7:
      fStepper = new G4ImplicitEuler( fEquation );
      fLocalStepper = new G4ImplicitEuler( fLocalEquation );
      G4cout<<"G4ImplicitEuler is called"<<G4endl;
      break;
    case 8:
      fStepper = new G4ExplicitEuler( fEquation );
      fLocalStepper = new G4ExplicitEuler( fLocalEquation );
      G4cout<<"G4ExplicitEuler is called"<<G4endl;
      break;
    default: fStepper = 0;
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPFieldSetup::SetFieldZValue(G4double fieldStrength)
{
  G4ThreeVector fieldSetVec(0.0, 0.0, fieldStrength);
  SetFieldValue( fieldSetVec );
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPFieldSetup::SetFieldValue(G4ThreeVector fieldVector)
{
  if(fElectricField) delete fElectricField;

  if(fieldVector != G4ThreeVector(0.,0.,0.))
  {
    fElectricField = new G4UniformElectricField(fieldVector);
  }
  else
  {
    // If the new field's value is Zero, then
    // setting the pointer to zero ensures
    // that it is not used for propagation.
    fElectricField = nullptr;
  }

  // Either
  //   - UpdateField() to reset all (ChordFinder, Equation);
  // UpdateField();
  //     or simply update the field manager & equation of motion
  //     with pointer to new field
  GetGlobalFieldManager()->SetDetectorField(fElectricField);
  fEquation->SetFieldObj(fElectricField);

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPFieldSetup::SetLocalFieldValue(G4ThreeVector fieldVector)
{
  if(fLocalElectricField) delete fLocalElectricField;

  if(fieldVector != G4ThreeVector(0.,0.,0.))
  {
    fLocalElectricField = new G4UniformElectricField(fieldVector);
  }
  else
  {
    // If the new field's value is Zero, then
    // setting the pointer to zero ensures
    // that it is not used for propagation.
    fLocalElectricField = nullptr;
  }

  // Either
  //   - UpdateField() to reset all (ChordFinder, Equation);
  // UpdateField();
  //     or simply update the field manager & equation of motion
  //     with pointer to new field
  GetLocalFieldManager()->SetDetectorField(fLocalElectricField);
  fEquation->SetFieldObj( fLocalElectricField );
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4FieldManager* MCPFieldSetup::GetGlobalFieldManager()
{
  return G4TransportationManager::GetTransportationManager()
                                  ->GetFieldManager();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4ThreeVector MCPFieldSetup::GetConstantFieldValue(G4ElectricField * electricField) const
{
  if ( ! electricField ) return G4ThreeVector();

  static G4double fieldValue[6],  position[4];
  position[0] = position[1] = position[2] = position[3] = 0.0;

  electricField->GetFieldValue( position, fieldValue);
  G4ThreeVector fieldVec(fieldValue[0], fieldValue[1], fieldValue[2]);

  return fieldVec;
}

void MCPFieldSetup::SetFieldTunableParameters(G4double deltaChordLength, 
                                              G4double deltaOneStep, 
                                              G4double epsilonMin, 
                                              G4double epsilonMax, 
                                              G4double deltaIntersection)
{
  fLocalChordFinder->SetDeltaChord(deltaChordLength);
  fLocalFieldManager->SetDeltaOneStep(deltaOneStep);
  fLocalFieldManager->SetMinimumEpsilonStep(epsilonMin);
  fLocalFieldManager->SetMaximumEpsilonStep(epsilonMax);
  fLocalFieldManager->SetDeltaIntersection(deltaIntersection);
  if(fFieldManager && fChordFinder)
  {
    fChordFinder->SetDeltaChord(deltaChordLength);
    fFieldManager->SetDeltaOneStep(deltaOneStep);
    fFieldManager->SetMinimumEpsilonStep(epsilonMin);
    fFieldManager->SetMaximumEpsilonStep(epsilonMax);
    fFieldManager->SetDeltaIntersection(deltaIntersection);
  }
}



















//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
