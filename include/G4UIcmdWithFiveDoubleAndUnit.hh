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
// G4UIcmdWithFiveDoubleAndUnit
//
// Class description:
//
// A concrete class of G4UIcommand. The command defined by this class
// takes a double value and a unit string.
// General information of G4UIcommand is given in G4UIcommand.hh

// Author: M.Asai, 1998
// --------------------------------------------------------------------
#ifndef G4UIcmdWithFiveDoubleAndUnit_hh
#define G4UIcmdWithFiveDoubleAndUnit_hh 1

#include "G4UIcommand.hh"

class G4UIcmdWithFiveDoubleAndUnit : public G4UIcommand
{
  public:
    G4UIcmdWithFiveDoubleAndUnit(const char* theCommandPath, G4UImessenger* theMessenger);



    // Set the parameter name for double parameters. Name is used by
    // the range checking function.
    // If "omittable" is set as true, the user of this command can omit
    // the value when the command is applied. If "omittable" is false,
    // the user must supply a value.
    // "currentAsDefault" flag is valid only if "omittable" is true. If this
    // flag is true, the current value is used as the default value when the
    // user omits the double parameter. If this flag is false, the value
    // given by the next SetDefaultValue() method is used
    void SetParameterName
    (const char * theName1, 
      const char * theName2, 
      const char * theName3, 
      const char * theName4, 
      const char * theName5,
      G4bool omittable,G4bool currentAsDefault);

    // Set the default value of the parameter. This default value is used
    // when the user of this command omits the parameter value, and
    // "omittable" is true and "currentAsDefault" is false
    void SetDefaultValue( double defVal1, double defVal2, double defVal3, double defVal4, double defVal5);

    // These three methods must be used alternatively.
    // The user cannot omit the unit as the second parameter of the command
    // if SetUnitCategory() or SetUnitCandidates() is used, while the unit
    // defined by SetDefaultUnit() method is used as the default unit so that
    // the user can omit the second parameter.
    // SetUnitCategory() defines the category of the units which will be
    // accepted.
    // The available categories can be found in G4SystemOfUnits.hh in 'global'
    // category. Only the units categorized in the given category are accepted
    // as the second parameter of the command.
    // SetUnitCandidates() defines the candidates of units. Units listed in
    // the argument of this method must be separated by space(s). Only the
    // units listed in the candidate list are accepted as the second parameter
    // of the command.
    // SetDefaultUnit() defines the default unit and also defines the category
    // of the allowed units. Thus only the units categorized as the given
    // default unit will be accepted
    void SetUnitCategory(const char * unitCategory);
    void SetUnitCandidates(const char * candidateList);
    void SetDefaultUnit(const char* defUnit);

};

#endif
