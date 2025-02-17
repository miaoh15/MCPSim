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
