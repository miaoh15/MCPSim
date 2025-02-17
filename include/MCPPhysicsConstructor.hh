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
#ifndef MCPPhysicsConstructor_h
#define MCPPhysicsConstructor_h 1

#include "G4VPhysicsConstructor.hh"
#include "globals.hh"

class MCPPhysicsConstructor : public G4VPhysicsConstructor{
    public:
        MCPPhysicsConstructor();
        ~MCPPhysicsConstructor();
    
    protected:
        virtual void ConstructParticle();
        virtual void ConstructProcess();
};

#endif