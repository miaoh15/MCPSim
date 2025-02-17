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
#ifndef Custom_h
#define Custom_h
#pragma once

// ROOT
#include "Math/Vector4D.h"
#include "TVector3.h"
#include "TFile.h"
#include "TMath.h"
#include "TTree.h"
#include "TVectorT.h"

typedef ROOT::Math::XYZTVector FV;
typedef std::vector<FV> vFV;

typedef std::vector<Int_t> vInt;
typedef TVectorT<Double_t> vDbl;
typedef std::vector<int> vint;
typedef std::vector<double> vdbl;

typedef std::vector<bool> vbool;
typedef std::vector<vbool> vvbool;
typedef unsigned int nint;
typedef std::vector<nint> vnint;
typedef std::vector<vint> vvint;
typedef std::vector<vdbl> vvdbl;

typedef std::string str;
typedef std::vector<std::string> vstr;

// CLHEP
#include "CLHEP/Vector/LorentzVector.h"
#include "CLHEP/Vector/ThreeVector.h"

typedef CLHEP::HepLorentzVector HepLV;
typedef std::vector<HepLV> vHepLV;

typedef CLHEP::Hep3Vector Hep3V;
typedef std::vector<Hep3V> vHep3V;

#endif /* OMEGAXIK_UTIL_CUSTOM_HPP */
