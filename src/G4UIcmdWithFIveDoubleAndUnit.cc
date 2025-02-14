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
//
// $Id$
//
//

#include "G4UIcmdWithFiveDoubleAndUnit.hh"
#include "G4Tokenizer.hh"
#include "G4UnitsTable.hh"
#include <sstream>
#include <vector>

G4UIcmdWithFiveDoubleAndUnit::G4UIcmdWithFiveDoubleAndUnit
(const char * theCommandPath,G4UImessenger * theMessenger)
:G4UIcommand(theCommandPath,theMessenger)
{
  G4UIparameter * dblParam1 = new G4UIparameter('d');
  SetParameter(dblParam1);
  G4UIparameter * dblParam2 = new G4UIparameter('d');
  SetParameter(dblParam2);
  G4UIparameter * dblParam3 = new G4UIparameter('d');
  SetParameter(dblParam3);
  G4UIparameter * dblParam4 = new G4UIparameter('d');
  SetParameter(dblParam4);
  G4UIparameter * dblParam5 = new G4UIparameter('d');
  SetParameter(dblParam5);
  G4UIparameter * untParam = new G4UIparameter('s');
  SetParameter(untParam);
  untParam->SetParameterName("Unit");
}


void G4UIcmdWithFiveDoubleAndUnit::SetParameterName
   (const char * theName1, 
    const char * theName2, 
    const char * theName3, 
    const char * theName4, 
    const char * theName5,
    G4bool omittable,G4bool currentAsDefault)
{
  G4UIparameter * theParam0 = GetParameter(0);
  theParam0->SetParameterName(theName1);
  theParam0->SetOmittable(omittable);
  theParam0->SetCurrentAsDefault(currentAsDefault);
  G4UIparameter * theParam1 = GetParameter(1);
  theParam1->SetParameterName(theName2);
  theParam1->SetOmittable(omittable);
  theParam1->SetCurrentAsDefault(currentAsDefault);
  G4UIparameter * theParam2 = GetParameter(2);
  theParam2->SetParameterName(theName3);
  theParam2->SetOmittable(omittable);
  theParam2->SetCurrentAsDefault(currentAsDefault);
  G4UIparameter * theParam3 = GetParameter(3);
  theParam3->SetParameterName(theName4);
  theParam3->SetOmittable(omittable);
  theParam3->SetCurrentAsDefault(currentAsDefault);
  G4UIparameter * theParam4 = GetParameter(4);
  theParam4->SetParameterName(theName5);
  theParam4->SetOmittable(omittable);
  theParam4->SetCurrentAsDefault(currentAsDefault);
}

void G4UIcmdWithFiveDoubleAndUnit::SetDefaultValue(
    double defVal1,
    double defVal2,
    double defVal3,
    double defVal4,
    double defVal5
)
{
  G4UIparameter * theParam0 = GetParameter(0);
  G4UIparameter * theParam1 = GetParameter(1);
  G4UIparameter * theParam2 = GetParameter(2);
  G4UIparameter * theParam3 = GetParameter(3);
  G4UIparameter * theParam4 = GetParameter(4);

  theParam0->SetDefaultValue(defVal1);
  theParam1->SetDefaultValue(defVal2);
  theParam2->SetDefaultValue(defVal3);
  theParam3->SetDefaultValue(defVal4);
  theParam4->SetDefaultValue(defVal5);
}


void G4UIcmdWithFiveDoubleAndUnit::SetUnitCategory(const char * unitCategory)
{
  SetUnitCandidates(UnitsList(unitCategory));
}

void G4UIcmdWithFiveDoubleAndUnit::SetUnitCandidates(const char * candidateList)
{
  G4UIparameter * untParam = GetParameter(5);
  G4String canList = candidateList;
  untParam->SetParameterCandidates(canList);
}

void G4UIcmdWithFiveDoubleAndUnit::SetDefaultUnit(const char * defUnit)
{
  G4UIparameter * untParam = GetParameter(5);
  untParam->SetOmittable(true);
  untParam->SetDefaultValue(defUnit);
  SetUnitCategory(CategoryOf(defUnit));
}
