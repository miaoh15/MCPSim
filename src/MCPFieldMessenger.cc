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
/// \file field/MCPField03/src/MCPFieldMessenger.cc
/// \brief Implementation of the MCPFieldMessenger class
//
//
//
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
#include "MCPFieldMessenger.hh"
#include "G4UnitsTable.hh"

#include "MCPFieldSetup.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWith3VectorAndUnit.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UIcmdWithFiveDoubleAndUnit.hh"

#include "G4SystemOfUnits.hh"
#include "G4Tokenizer.hh"
#include "G4UnitsTable.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPFieldMessenger::MCPFieldMessenger(MCPFieldSetup* fieldSetup)
 : G4UImessenger(),
   fEMfieldSetup(fieldSetup),
   fFieldDir(0),
   fStepperCmd(0),
   fMagFieldZCmd(0),
   fMagFieldCmd(0),
   fLocalMagFieldCmd(0),
   fMinStepCmd(0),
   fUpdateCmd(0)
{
  fFieldDir = new G4UIdirectory("/MCPField/");
  fFieldDir->SetGuidance("MCP field tracking control.");

  fStepperCmd = new G4UIcmdWithAnInteger("/MCPField/setStepperType",this);
  fStepperCmd->SetGuidance("Select stepper type for magnetic field");
  fStepperCmd->SetParameterName("choice",true);
  fStepperCmd->SetDefaultValue(4);
  fStepperCmd->AvailableForStates(G4State_PreInit,G4State_Idle);

  fUpdateCmd = new G4UIcmdWithoutParameter("/MCPField/update",this);
  fUpdateCmd->SetGuidance("Update calorimeter geometry.");
  fUpdateCmd->SetGuidance("This command MUST be applied before \"beamOn\" ");
  fUpdateCmd->SetGuidance("if you changed geometrical value(s).");
  fUpdateCmd->AvailableForStates(G4State_Idle);
 
  fMagFieldZCmd = new G4UIcmdWithADoubleAndUnit("/MCPField/setFieldZ",this);
  fMagFieldZCmd->SetGuidance("Define global magnetic field.");
  fMagFieldZCmd->SetGuidance("Global magnetic field will be in Z direction.");
  fMagFieldZCmd->SetParameterName("Bz",false,false);
  fMagFieldZCmd->SetDefaultUnit("tesla");
  fMagFieldZCmd->AvailableForStates(G4State_Idle);
 
  fMagFieldCmd = new G4UIcmdWith3VectorAndUnit("/MCPField/setField",this);
  fMagFieldCmd->SetGuidance("Define global magnetic field.");
  fMagFieldCmd->SetParameterName("Bx","By","Bz",false,false);
  fMagFieldCmd->SetDefaultUnit("tesla");
  fMagFieldCmd->AvailableForStates(G4State_Idle);
 
  fLocalMagFieldCmd = new G4UIcmdWith3VectorAndUnit("/MCPField/setLocalField",this);
  fLocalMagFieldCmd->SetGuidance("Define local magnetic field.");
  fLocalMagFieldCmd->SetParameterName("Blx","Bly","Blz",false,false);
  fLocalMagFieldCmd->SetDefaultUnit("tesla");
  fLocalMagFieldCmd->AvailableForStates(G4State_Idle);
 
  fMinStepCmd = new G4UIcmdWithADoubleAndUnit("/MCPField/setMinStep",this);
  fMinStepCmd->SetGuidance("Define minimal step");
  fMinStepCmd->SetGuidance("Magnetic field will be in Z direction.");
  fMinStepCmd->SetParameterName("min step",false,false);
  fMinStepCmd->SetDefaultUnit("mm");
  fMinStepCmd->AvailableForStates(G4State_Idle);

  fTunableCmd = new G4UIcmdWithFiveDoubleAndUnit("/MCPField/setTuning",this);
  fTunableCmd->SetGuidance("Set tuning parameters");
  fTunableCmd->SetParameterName( 
    "deltaChordLength",  
    "deltaOneStep",  
    "epsilonMin",
    "epsilonMax",
    "deltaIntersection",
    false,
    false);
  fTunableCmd->SetDefaultUnit("mm");
  
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

MCPFieldMessenger::~MCPFieldMessenger()
{
  delete fStepperCmd;
  delete fMagFieldZCmd;
  delete fMagFieldCmd;
  delete fLocalMagFieldCmd;
  delete fMinStepCmd;
  delete fFieldDir;
  delete fUpdateCmd;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void MCPFieldMessenger::SetNewValue( G4UIcommand* command, G4String newValue)
{
  if( command == fStepperCmd )
    fEMfieldSetup->SetStepperType(fStepperCmd->GetNewIntValue(newValue));
  if( command == fUpdateCmd )
    fEMfieldSetup->UpdateField();
  if( command == fMagFieldZCmd )
  {
    fEMfieldSetup->SetFieldZValue(fMagFieldZCmd->GetNewDoubleValue(newValue));
    // Check the value
    G4cout << "Set global field value to " <<
      fEMfieldSetup->GetGlobalFieldValue() / gauss << " Gauss " << G4endl;
  }
  if( command == fMagFieldCmd )
  {
    fEMfieldSetup->SetFieldValue(fMagFieldCmd->GetNew3VectorValue(newValue));
    // Check the value
    G4cout << "Set global field value to " <<
      fEMfieldSetup->GetGlobalFieldValue() / gauss << " Gauss " << G4endl;
  }
  if( command == fLocalMagFieldCmd )
  {
    fEMfieldSetup->SetLocalFieldValue(fLocalMagFieldCmd->GetNew3VectorValue(newValue));
    fEMfieldSetup->UpdateField();
    // Check the value
    G4cout << "Set local field value to " <<
      fEMfieldSetup->GetLocalFieldValue() / gauss << " Gauss " << G4endl;
  }
  if( command == fMinStepCmd )
    fEMfieldSetup->SetMinStep(fMinStepCmd->GetNewDoubleValue(newValue));

  if( command == fTunableCmd )
  {
    G4Tokenizer tok(newValue);
    double par1 = StoD(tok());
    double par2 = StoD(tok());
    double par3 = StoD(tok());
    double par4 = StoD(tok());
    double par5 = StoD(tok());
    double unitpar = G4UnitDefinition::GetValueOf(tok());
    fEMfieldSetup->SetFieldTunableParameters(par1*unitpar,par2*unitpar,par3*unitpar,par4*unitpar,par5*unitpar);
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
