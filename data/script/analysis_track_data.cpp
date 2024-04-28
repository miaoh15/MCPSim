#include <iostream>
#include "TCanvas.h"
#include <vector>
#include "TH1.h"
#include "TF1.h"
#include "TTree.h"
#include "TFile.h"
#include "TString.h"
#include "TSystem.h"
#include "TChain.h"
#include "TMath.h"
#include "Math/LorentzVector.h"
#include "Math/PxPyPzE4D.h"
#include "Math/Vector4D.h"
#include "Math/Vector3D.h"
#include <map>
#include "TSystem.h"
#include <stdlib.h>
#include "G4ThreeVector.hh"
#include "THStack.h"
#include "TStyle.h"


using namespace std;

typedef ROOT::Math::XYZVector ROOTThreeVector;
typedef ROOT::Math::XYZTVector Fv;
typedef vector<Fv> vFv;
typedef vector<int> vint;
typedef vector<double> vdbl;
const double MassOfElectron = 0.51099895000e6; //eV Unite

// gSystem->Load("libPhysics.so");


class Element
{
public:
    Element(int self_id = 0, int parent_id = -1);
    ~Element() {};
    int GetSelfID() {return SelfID;}
    int GetParent() {return ParentID;}
    vector<int> GetChildren() {return ChildrenID;}
    void SetParent(int p) {ParentID = p;}
    void SetSelfID(int s) {SelfID = s;}
    void AppendChildren(int c);
    void AppendChildren(vector<int> & vect_child);
    void SetPre4PosAnd4Momentum(double x = 0, double y = 0, double z = 0, double t = 0, double mX = 0, double mY = 0, double mZ = 0, double E = 0);
    void SetPost4PosAnd4Momentum(double x = 0, double y = 0, double z = 0, double t = 0, double mX = 0, double mY = 0, double mZ = 0, double E = 0);
    vector<double> GetPre4PosAnd4Momentum() {return Pre4Dynamic;}
    vector<double> GetPost4PosAnd4Momentum() {return Post4Dynamic;}
    vector<double> GetDeltaPos();
    double GetDeltaE();
    void AddChildNum() {NumOfChild++;}
    short GetChildNum() {return NumOfChild;}

private:
    int ParentID;
    int SelfID;
    short NumOfChild;
    vector<int> ChildrenID;
    vector<double> Pre4Dynamic;
    vector<double> Post4Dynamic;
    double deltaX;
    double deltaY;
    double deltaZ;
    double deltaE;
};

typedef map<int, Element> LevelElement;

class TheTree
{
public:
    TheTree(int level, Element ele);
    ~TheTree() {};
    void PushBack(Element ele);
    vector<Element> GetLevel(int level);
    int GetLevels() {return NumOfLevel;}
    Element FindElementByID(int id);
    vector<LevelElement> * GetTreeData() {return &MyTree;}
private:
    int NumOfLevel;
    vector<LevelElement> MyTree;
};


void show_track_message()
{
    TString file_name = "../../build/hello.root";
    TFile file_handle = TFile(file_name, "read");
    TTree * EventTree  = nullptr;
    EventTree = (TTree*) file_handle.Get("event");
    // 创建变量
    vFv * track_pos = new vFv();
    vFv * track_momentum = new vFv();
    vFv * post_track_pos = new vFv();
    vFv * post_track_momentum = new vFv();
    vint * track_id = new vint();
    vint * parent_id = new vint();

    // Set Address
    EventTree->SetBranchAddress("Pos", &track_pos);
    EventTree->SetBranchAddress("P", &track_momentum);
    EventTree->SetBranchAddress("Pos_e", &post_track_pos);
    EventTree->SetBranchAddress("P_e", &post_track_momentum);
    EventTree->SetBranchAddress("TrackID", &track_id);
    EventTree->SetBranchAddress("ParentID", &parent_id);

    size_t entries = EventTree->GetEntries();
    for (size_t i = 0; i< entries; ++i)
    {
        EventTree->GetEntry(i);
        cout << setw(10) << left << "TrackID" << setw(10) << left << "ParentID" << setw(10) << right << "PosZ" << endl;
        auto ele = Element(track_id->at(0), parent_id->at(0));
        auto tree_struction = TheTree(0, ele);
        for(size_t j=1; j<track_pos->size();++j)
        {
            Element thisele = Element(track_id->at(j), parent_id->at(j));
            thisele.SetPre4PosAnd4Momentum(track_pos->at(j).X(), track_pos->at(j).Y(),
                                           track_pos->at(j).Z(), track_pos->at(j).T(),
                                           track_momentum->at(j).X(),track_momentum->at(j).Y(),
                                           track_momentum->at(j).Z(), track_momentum->at(j).T());
            thisele.SetPost4PosAnd4Momentum(post_track_pos->at(j).X(), post_track_pos->at(j).Y(),
                                            post_track_pos->at(j).Z(), post_track_pos->at(j).T(),
                                            post_track_momentum->at(j).X(), post_track_momentum->at(j).Y(),
                                            post_track_momentum->at(j).Z(), post_track_momentum->at(j).T());
            tree_struction.PushBack(thisele);
            cout << setw(10) << left << track_id->at(j) << setw(10) << left << parent_id->at(j) << setw(10) << right << track_pos->at(j).Z()<< endl;
        }
        cout << "Levels: " << tree_struction.GetLevels() << endl;
        for (int i = -1; i< 20; i++)
        {
            cout << "level " << i << ": " << tree_struction.GetLevel(i).size() << endl;
        }
        //展示一个倍增链
        int id = 596;
        int parentid = 596;
        while(parentid > 1)
        {
            cout << "this id: " << id << "\n";
            auto theele = tree_struction.FindElementByID(id);
            parentid = theele.GetParent(); id = theele.GetSelfID();
            auto pretrack = theele.GetPre4PosAnd4Momentum(); auto posttrack = theele.GetPost4PosAnd4Momentum();
            cout << "ID: " << id << "\tPID: " << parentid << "\tPreZ: " << pretrack.at(2) << "\tPostZ: " << posttrack.at(2) << "==>\n";
            id = parentid;
        }
    }
}


Element::Element(int self_id, int parent_id)
{
    SelfID = self_id;
    ParentID = parent_id;
    Pre4Dynamic.resize(8);
    Post4Dynamic.resize(8);
    deltaX = 0;
    deltaY = 0;
    deltaZ = 0;
    deltaE = 0;
    NumOfChild = 0;
}

void Element::AppendChildren(int c)
{
    ChildrenID.push_back(c);
}
void Element::AppendChildren(vector<int> &vect_child)
{
    for (auto i: vect_child)
    {
        ChildrenID.push_back(i);
    }
}

void Element::SetPre4PosAnd4Momentum(double x, double y, double z, double t, double mX, double mY, double mZ, 
                                     double E)
{
    Pre4Dynamic.at(0) = x; Pre4Dynamic.at(1) = y; Pre4Dynamic.at(2) = z; Pre4Dynamic.at(3) = t;
    Pre4Dynamic.at(4) = mX; Pre4Dynamic.at(5) = mY; Pre4Dynamic.at(6) = mZ; Pre4Dynamic.at(7) = E;
}

void Element::SetPost4PosAnd4Momentum(double x, double y, double z, double t, double mX, double mY, double mZ,
                                      double E)
{
    Post4Dynamic.at(0) = x; Post4Dynamic.at(1) = y; Post4Dynamic.at(2) = z; Post4Dynamic.at(3) = t;
    Post4Dynamic.at(4) = mX; Post4Dynamic.at(5) = mY; Post4Dynamic.at(6) = mZ; Post4Dynamic.at(7) = E;
}

vector<double> Element::GetDeltaPos() {
    if (deltaX == 0 or deltaY == 0 or deltaZ == 0)
    {
        deltaX = Post4Dynamic.at(0) - Pre4Dynamic.at(0);
        deltaY = Post4Dynamic.at(1) - Pre4Dynamic.at(1);
        deltaZ = Post4Dynamic.at(2) - Pre4Dynamic.at(2);
        return vector<double> {deltaX, deltaY, deltaZ};
    }
    else
        return vector<double> {deltaX, deltaY, deltaZ};
}

double Element::GetDeltaE() {
    if (deltaE == 0)
        return Post4Dynamic.at(7) - Pre4Dynamic.at(7);
    else
        return deltaE;
}

TheTree::TheTree(int level, Element ele)
{
    NumOfLevel = 1;
    LevelElement thisele; thisele[level] = ele;
    MyTree.push_back(thisele);
}

void TheTree::PushBack(Element ele)
{
    LevelElement level_element;
    int parent_id = ele.GetParent();
    // cout << "Mytree size: " << MyTree.size() << endl;
    // cout << "ele id: :" << MyTree.at(0)[0].GetSelfID() << endl;
    // cout << "ele id: :" << ele.GetSelfID() << endl;
    for (int i = MyTree.size() - 1; i>=0; i--)
    {
        for (auto &n: MyTree.at(i))
        {
            // cout << n.first << endl;
            if(n.second.GetSelfID() == parent_id)
            {
                // cout << "eleid: " << ele.GetSelfID() << "\tparentid: " << parent_id<< "\t parent genrate: " << n.first <<endl;  
                level_element[n.first+1] = ele;
                n.second.AddChildNum();
                if (n.first+1 > NumOfLevel)
                    NumOfLevel = n.first +1;
                break;
            }
        }
        if (level_element.size()>=1)
        {
            break;
        }
    }
    if(level_element.size() == 0)
    {
        level_element[-1] = ele;
    }
    MyTree.push_back(level_element);
}

vector<Element> TheTree::GetLevel(int level)
{
    vector<Element> vEle;
    for (auto & ele: MyTree)
    {
        for(auto & n: ele)
        {
            if(n.first == level)
                vEle.push_back(n.second);
        }
    }
    return vEle;
}

Element TheTree::FindElementByID(int id) {
    for(auto & themap: MyTree)
    {
        for (auto & key_and_val: themap)
        {
            if (key_and_val.second.GetSelfID() == id)
                return key_and_val.second;
        }
    }
    cout << "Cant Find Element" << endl;
    return Element(0, 0);
}

int test()
{
    int trackid[8] = {1, 2, 3, 7, 9, 4, 5, 6};
    int parentid[8] = {0, 1, 2, 3, 3, 1, 4, 4};
    vector<Element> vEle;
    for (int i = 0; i< 8;i++)
    {
        vEle.push_back(Element(trackid[i], parentid[i]));
    }
    for (auto & item: vEle)
    {
        cout << "self id: " << item.GetSelfID() << "\t\tParent: " << item.GetParent() << endl;
    }

    TheTree tree_struct(0, vEle.at(0));
    for (vector<Element>::iterator it = vEle.begin()+1; it!= vEle.end(); ++it)
    {
        cout << "outside: " << it->GetSelfID() << endl;
        tree_struct.PushBack(*it);
    } 
    cout << "Levels: " << tree_struct.GetLevels() << endl;
    auto G2data = tree_struct.GetLevel(2);
    for (auto&  item: G2data)
    {
        cout << "item id: " << item.GetSelfID() << endl;
    }
    return 0;
}


int analysis_track()
{
    TString file_name = "../../build/hello.root";
    TChain EventTree("event");
    EventTree.Add(file_name);
    // creat variation
    vFv * pre_pos = new vFv();
    vFv * pre_momentum = new vFv();
    vFv * post_pos = new vFv();
    vFv * post_momentum = new vFv();
    vint * track = new vint();
    vint * parent = new vint();
    vdbl * pre_energy = new vdbl();
    vdbl * post_energy = new vdbl();
    // set branch address
    EventTree.SetBranchAddress("TrackID", &track);
    EventTree.SetBranchAddress("ParentID", &parent);
    EventTree.SetBranchAddress("Pos", &pre_pos);
    EventTree.SetBranchAddress("P", &pre_momentum);
    EventTree.SetBranchAddress("Pos_e", &post_pos);
    EventTree.SetBranchAddress("P_e", &post_momentum);
    EventTree.SetBranchAddress("kEnergy", &pre_energy);
    EventTree.SetBranchAddress("kEnergy_e", &post_energy);

    int total = EventTree.GetEntries();
    // first track
    auto ele = Element(1, 0);
    auto TreeData = TheTree(0, ele);
    // other track
    for (int i=0; i < total; ++i)
    {
        EventTree.GetEntry(i);
        for (size_t j = 1; j < track->size(); ++j)
        {
            ele = Element(track->at(j), parent->at(j));
            ele.SetPre4PosAnd4Momentum(pre_pos->at(j).X(), pre_pos->at(j).Y(),
                                       pre_pos->at(j).Z(), pre_pos->at(j).T(),
                                       pre_momentum->at(j).X(), pre_momentum->at(j).Y(),
                                       pre_momentum->at(j).Z(),pre_energy->at(j));
            ele.SetPost4PosAnd4Momentum(post_pos->at(j).X(), post_pos->at(j).Y(),
                                       post_pos->at(j).Z(), post_pos->at(j).T(),
                                       post_momentum->at(j).X(), post_momentum->at(j).Y(),
                                       post_momentum->at(j).Z(), post_energy->at(j));
//            cout << "\t\tpost energy: " << post_momentum->at(j).T() <<"\t\tDelta Energy: "
//                 << pre_momentum->at(j).T() - post_momentum->at(j).T()  << "\t\tGetDeltaEnergy: " << ele.GetDeltaE() <<  endl;
            TreeData.PushBack(ele);
        }
    }
    // show levels construction
    cout << "Levels: " << TreeData.GetLevels() << endl;
    for (int i = 0; i <= TreeData.GetLevels(); ++i)
    {
        cout << "level: " << i << "\tnumber of electron: " << TreeData.GetLevel(i).size() << endl;
    }
    for (int i = 0; i <= TreeData.GetLevels(); ++i)
    {
        cout << "level: " << i << "\tnumber of electron: " << TreeData.GetLevel(i).size() << endl;
        vector<Element> every_element = TreeData.GetLevel(i);
        for (auto & item : every_element)
        {
            cout << "TrackID: " << item.GetSelfID() << "\t " << "Delta Z: " << item.GetDeltaPos().at(2)
                 << "\t Delta Energy: " << item.GetDeltaE() << "\t Children Num: " << item.GetChildNum()
                 << "\t Begin Energy: "<< item.GetPre4PosAnd4Momentum().at(7) << endl;
        }
    }

    double mcp_thickness = 0.42; // 单位是mm
    auto hist1 = new TH1F("deltaZ", "deltaZ distribution", 545, -0.03, 0.17);
    auto hist2 = new TH1F("SEY", "second electron yield", 15, 0, 15);
    auto hist3 = new TH1F("Energy", "Delta Energy distribution", 300, -100, 350);
    auto hist4 = new TH1F("Start Energy", "Start Energy", 300, 0, 150);
    auto hist5 = new TH1F("End Energy", "End Energy", 300, 0, 350);
    auto tree_data = TreeData.GetTreeData();
    for (auto & item: (*tree_data))
    {
        for (auto & n: item)
        {
            if (n.second.GetPre4PosAnd4Momentum().at(2) > - mcp_thickness/2.0 and
                n.second.GetPost4PosAnd4Momentum().at(2) < mcp_thickness/2.0)
            {
                hist1->Fill( n.second.GetDeltaPos().at(2));
                hist2->Fill(n.second.GetChildNum());
                hist3->Fill(n.second.GetDeltaE());
                hist4->Fill(n.second.GetPre4PosAnd4Momentum().at(7));
                hist5->Fill(n.second.GetPost4PosAnd4Momentum().at(7));
            }
        }
    }
    hist1->GetXaxis()->SetTitle("Length/mm");
    hist3->GetXaxis()->SetTitle("Energy/eV");
    auto c1 = new TCanvas("c1", "c1", 800, 600);
    c1->Divide(3, 2);
    c1->cd(1);
    hist1->Draw();
    c1->cd(2);
    hist2->Draw();
    c1->cd(3);
    hist3->Draw();
    c1->cd(4);
    hist4->Draw();
    c1->cd(5);
    hist5->Draw();
//    auto c2 = new TCanvas("c2", "c2", 800, 600);
//    hist4->Draw();



    return 0;
}

// 此脚本主要分析track的的各种成分的比例
// 需要存在Track.root此文件， 内部存在两个TTree
// 两个TTree的名字分别为
// 1. TrackMessage
// 2. TrackType

class MyTrackType
{
public:
    MyTrackType(int trackid = -1, int type = -1);
    int GetTrackID() {return id;};
    int GetType() {return tp;};
private:
    int id;
    int tp;
};
MyTrackType::MyTrackType(int trackid, int type)
{
    id = trackid;
    tp = type;
}

void swapMyTrackType(MyTrackType * tp1, MyTrackType * tp2)
{
    MyTrackType  tp3 = MyTrackType();
    tp3 = *tp1;
    *tp1 = *tp2;
    *tp2 = tp3;
}

int partition(MyTrackType * tplist, int l, int r)
{
    int ra = rand() % (r-l+1) + l;
    swapMyTrackType(&tplist[l], &tplist[ra]);
    int i = l;
    int j = r;
    while(i<j)
    {
        while(i<j && tplist[j].GetTrackID() >= tplist[l].GetTrackID()) j--;
        while(i<j && tplist[i].GetTrackID() <= tplist[l].GetTrackID()) i++;
        swapMyTrackType(&tplist[i], &tplist[j]);
    }
    swapMyTrackType(&tplist[i], &tplist[l]);
    return i;
}

void quickSort(MyTrackType * tplist, int l , int r)
{
    // 停止递归的条件
    if (l >=r ) return;
    int i = partition(tplist, l, r);
    quickSort(tplist, l, i-1);
    quickSort(tplist, i+1, r);
}





ROOTThreeVector GetCenterVector(double thickness, double RTorus, ROOTThreeVector trackpoint)
{
    double center_x = TMath::Sqrt(RTorus * RTorus - thickness * thickness / 4.0);
    double collideZ = trackpoint.z();
    double cross_section_circle_x = center_x - TMath::Sqrt(RTorus * RTorus - collideZ * collideZ);
    ROOTThreeVector CrossSectionCircleCenter(cross_section_circle_x, 0, collideZ);
    return trackpoint - CrossSectionCircleCenter;
}

int TrackType()
{
    gSystem->AddIncludePath("-I/usr/include/Geant4/");

    // 读取Tracking.root文件中的TrackMessage的TTree和TrackType的TTree， 
    // 将所有Track的VertexProcessing类型标柱出来写到新的root文件中


    // MCP 几何参数
    double thickness = 1; // mm
    double Rtours = 1.5; // mm

    // 读取Tracking.root文件
    auto trackFile = new TFile("Tracking.root", "read");
    // 准备两个空指针TTree
    TTree *trackMessage = nullptr;
    TTree *trackType = nullptr;

    // 提取TrackMessage这个Tree， 并且分配变量指针进行读取
    trackMessage = (TTree*) trackFile->Get("TrackMessage");
    int trackID1 = -1;
    int parentID = -1;
    double posX = 0;
    double posY = 0;
    double posZ = 0;
    double delX = 0;
    double delY = 0;
    double delZ = 0;
    double Energy = 0;
    double VertexEnergy = 0;

    trackMessage->SetBranchAddress("trackID", &trackID1);
    trackMessage->SetBranchAddress("ParentID", &parentID);
    trackMessage->SetBranchAddress("positionX", &posX);
    trackMessage->SetBranchAddress("positionY", &posY);
    trackMessage->SetBranchAddress("positionZ", &posZ);
    trackMessage->SetBranchAddress("DeltaX", &delX);
    trackMessage->SetBranchAddress("DeltaY", &delY);
    trackMessage->SetBranchAddress("DeltaZ", &delZ);
    trackMessage->SetBranchAddress("Energy", &Energy);
    trackMessage->SetBranchAddress("VertexEnergy", &VertexEnergy);

    // 提取TrackType这个Tree， 分配变量进行读取
    trackType = (TTree*) trackFile->Get("TrackType");
    int trackID2 = 0;
    int Type = -1;
    trackType->SetBranchAddress("trackID", &trackID2);
    trackType->SetBranchAddress("GenType", &Type);
    // new variable to fill in new TTree
    int newtrackID , newparentID, newType;
    double newposX , newposY , newposZ , newdelX , newdelY , newdelZ , newEnergy , newVertexEnergy, angle;

    // 创建新的root问夹和TTree用于存储处理后的数据
    auto newfile = new TFile("TrackAndType.root", "recreate");
    auto newtree = new TTree("trackType", "recording track message and generation type");
    newtree->Branch("trackID", &newtrackID);
    newtree->Branch("ParentID", &newparentID);
    newtree->Branch("VertexProcessType", &newType);
    newtree->Branch("positionX", &newposX);
    newtree->Branch("positionY", &newposY);
    newtree->Branch("positionZ", &newposZ);
    newtree->Branch("DeltaX", &newdelX);
    newtree->Branch("DeltaY", &newdelY);
    newtree->Branch("DeltaZ", &newdelZ);
    newtree->Branch("Energy", &newEnergy);
    newtree->Branch("VertexEnergy", &newVertexEnergy);
    newtree->Branch("Angle", &angle);

    auto xAxes = ROOTThreeVector(1, 0, 0);
    auto yAxes = ROOTThreeVector(0, 1, 0);
    auto zAxes = ROOTThreeVector(0, 0, 1);

    size_t MessageN =  trackMessage->GetEntries();
    size_t TypeN = trackType->GetEntries();
    for (size_t i = 0; i < MessageN ; ++i)
    {
        trackMessage->GetEntry(i);
        for (size_t j = 0; j < TypeN; ++j)
        {
            trackType->GetEntry(j);
            if(parentID == trackID2)
                break;
        }
        newtrackID = trackID1; newparentID = parentID; newType = Type;
        newposX = posX; newposY = posY; newposZ = posZ;
        newdelX = delX; newdelY = delY; newdelZ = delZ;
        newEnergy = Energy; newVertexEnergy = VertexEnergy;
        auto thevector = GetCenterVector(thickness, Rtours, ROOTThreeVector(posX, posY, posZ));
        auto hepvector = new G4ThreeVector(thevector.x(), thevector.y(), thevector.z());

        if(posY > 0)
            angle = TMath::ACos(thevector.Dot(xAxes) / TMath::Sqrt(thevector.Mag2()));
        else
            angle =2*TMath::Pi() - TMath::ACos(thevector.Dot(xAxes) / TMath::Sqrt(thevector.Mag2())); 
        newtree->Fill();
        
        // cout << i << "\tmagvalue: " << TMath::Sqrt(thevector.Mag2()) << "\t angle with x axes: " << angle << endl;
        // cout << i << "\t CLHEP:Hep3Vector: " << hepvector->mag()  << "\tangle phi: "<< hepvector->phi() << "\tangle theta: " << hepvector->theta() << endl;

        // cout << setprecision(15) << posX << "\t" << posY << "\t" << posZ << endl;
        cout << "process: "<< i << "/" << MessageN << "\r";
    }
    newfile->Write();
    newfile->Close();


    return 0;
}

int DrawHistStack()
{
    auto deltaZh1 = new TH1D("deltazh1", "delta Z of elastic", 400, -0.05, 0.15);
    auto deltaZh2 = new TH1D("deltazh2", "delta Z of rediff", 400, -0.05, 0.15);
    auto deltaZh3 = new TH1D("deltazh3", "delta Z of true secondary", 400, -0.05, 0.15);
    auto energyh1 = new TH1D("energyh1", "Energy of elastic", 300, 0, 0.15e-3);
    auto energyh2 = new TH1D("energyh2", "Energy of rediff", 300, 0, 0.15e-3);
    auto energyh3 = new TH1D("energyh3", "Energy of true secondary", 300, 0, 0.15e-3);
    auto VertexEnergyh1 = new TH1D("vertexEnergy1", "Vertext Energy of elastic", 300, 0, 0.15e-3);
    auto VertexEnergyh2 = new TH1D("vertexEnergy2", "Vertext Energy of rediff", 300, 0, 0.15e-3);
    auto VertexEnergyh3 = new TH1D("vertexEnergy3", "Vertext Energy of true secondary", 300, 0, 0.15e-3);
    auto angle1 = new TH1D("angle1", "Angle with x axes of elastic", 300, 0, 2*TMath::Pi());
    auto angle2 = new TH1D("angle2", "Angle with x axes rediff", 300, 0, 2*TMath::Pi());
    auto angle3 = new TH1D("angle3", "Angle with x axes true secondary", 300, 0, 2*TMath::Pi());
    auto ff = new TFile("TrackAndType.root", "READ");
    TTree * mytr = nullptr;
    mytr = (TTree * )ff->Get("trackType");

    // new variable to fill in new TTree
    int newtrackID , newparentID, newType;
    double newposX , newposY , newposZ , newdelX , newdelY , newdelZ , newEnergy , newVertexEnergy, angle;

    // 创建新的root问夹和TTree用于存储处理后的数据
    mytr->SetBranchAddress("trackID", &newtrackID);
    mytr->SetBranchAddress("ParentID", &newparentID);
    mytr->SetBranchAddress("VertexProcessType", &newType);
    mytr->SetBranchAddress("positionX", &newposX);
    mytr->SetBranchAddress("positionY", &newposY);
    mytr->SetBranchAddress("positionZ", &newposZ);
    mytr->SetBranchAddress("DeltaX", &newdelX);
    mytr->SetBranchAddress("DeltaY", &newdelY);
    mytr->SetBranchAddress("DeltaZ", &newdelZ);
    mytr->SetBranchAddress("Energy", &newEnergy);
    mytr->SetBranchAddress("VertexEnergy", &newVertexEnergy);
    mytr->SetBranchAddress("Angle", &angle);

    size_t TotalEntries = mytr->GetEntries();
    for (size_t row = 0; row < TotalEntries; ++row)
    {
        mytr->GetEntry(row);
        if (newType == 0)
        {
            deltaZh1->Fill(newdelZ); deltaZh1->SetFillColor(kRed);
            energyh1->Fill(newEnergy); energyh1->SetFillColor(kRed);
            VertexEnergyh1->Fill(newVertexEnergy); VertexEnergyh1->SetFillColor(kRed);
            angle1->Fill(angle); angle1->SetFillColor(kRed);
        }
        else if(newType == 1)
        {
            deltaZh2->Fill(newdelZ); deltaZh2->SetFillColor(kBlue);
            energyh2->Fill(newEnergy); energyh2->SetFillColor(kBlue);
            VertexEnergyh2->Fill(newVertexEnergy); VertexEnergyh2->SetFillColor(kBlue);
            angle2->Fill(angle); angle2->SetFillColor(kBlue);
        }
        else if(newType == 2)
        {
            deltaZh3->Fill(newdelZ); deltaZh3->SetFillColor(kGreen);
            energyh3->Fill(newEnergy); energyh3->SetFillColor(kGreen);
            VertexEnergyh3->Fill(newVertexEnergy); VertexEnergyh3->SetFillColor(kGreen);
            angle3->Fill(angle); angle3->SetFillColor(kGreen);
        }
        else
            continue;

    }
    auto hs_delta = new THStack("hs_delta", "delta Z histgram stack");
    auto hs_energy = new THStack("hs_energy", "energy of simulator");
    auto hs_vertex = new THStack("hs_vertex", "vertex energy");
    auto hs_angle = new THStack("hs_angle", "angle distribution of track");
    hs_delta->Add(deltaZh1); hs_delta->Add(deltaZh2); hs_delta->Add(deltaZh3);
    hs_energy->Add(energyh1);  hs_energy->Add(energyh2); hs_energy->Add(energyh3); 
    hs_vertex->Add(VertexEnergyh1); hs_vertex->Add(VertexEnergyh2); hs_vertex->Add(VertexEnergyh3);
    hs_angle->Add(angle1); hs_angle->Add(angle2); hs_angle->Add(angle3);

    auto cav = new TCanvas("cav", "Track infomation", 800, 800);
    cav->Divide(2, 2);
    cav->cd(1);
    hs_delta->Draw("nostack");
    cav->cd(2);
    hs_energy->Draw("nostack");
    cav->cd(3);
    hs_vertex->Draw("nostack");
    cav->cd(4);
    hs_angle->Draw("nostack");

    return 0;
}


int QuickSortTrack()
{
    auto trackFile = new TFile("Tracking.root", "read");
    // 准备两个空指针TTree
    TTree *trackType = nullptr;



    // 提取TrackType这个Tree， 分配变量进行读取
    trackType = (TTree*) trackFile->Get("TrackType");
    int trackID2 = -1;
    int Type = -1;
    trackType->SetBranchAddress("trackID", &trackID2);
    trackType->SetBranchAddress("GenType", &Type);

    int TotalEntries = trackType->GetEntries();
    MyTrackType * tplist = new MyTrackType[TotalEntries];
    for (int i = 0; i < TotalEntries; ++i)
    {
        cout << i << endl;
        trackType->GetEntry(i);
        tplist[i] = MyTrackType(trackID2, Type);
    }
    cout << "Pre" << endl;
    for(int i =0; i< TotalEntries; ++i)
    {
        cout << "index " << i << "\tTrackID: " << tplist[i].GetTrackID() << endl;
    }
    quickSort(tplist, 0, TotalEntries-1);
    cout << "After" << endl;
    for(int i =0; i< TotalEntries; ++i)
    {
        cout << "index " << i << "\tTrackID: " << tplist[i].GetTrackID() << endl;
    }
    

    return 0;
}


int ReadAndFit()
{
    auto deltaZh1 = new TH1D("deltazh1", "delta Z of elastic", 400, -0.05 * 1e3, 0.15 * 1e3);
    auto deltaZh2 = new TH1D("deltazh2", "delta Z of rediff", 400, -0.05 * 1e3, 0.15 * 1e3);
    auto deltaZh3 = new TH1D("deltazh3", "delta Z of true secondary", 400, -0.05 * 1e3, 0.15 * 1e3);
    auto deltaZh4 = new TH1D("deltazh4", "delta Z of totoal", 400, -0.05 * 1e3, 0.15 * 1e3);
    auto energyh1 = new TH1D("energyh1", "Energy of elastic", 300, 0, 0.15e-3 * 1e6);
    auto energyh2 = new TH1D("energyh2", "Energy of rediff", 300, 0, 0.15e-3 * 1e6);
    auto energyh3 = new TH1D("energyh3", "Energy of true secondary", 300, 0, 0.15e-3 * 1e6);
    auto energyh4 = new TH1D("energyh4", "Energy of total", 300, 0, 0.15e-3 * 1e6);
    auto VertexEnergyh1 = new TH1D("vertexEnergy1", "Vertext Energy of elastic", 300, 0, 0.15e-3 * 1e6);
    auto VertexEnergyh2 = new TH1D("vertexEnergy2", "Vertext Energy of rediff", 300, 0, 0.15e-3 * 1e6);
    auto VertexEnergyh3 = new TH1D("vertexEnergy3", "Vertext Energy of true secondary", 300, 0, 0.15e-3 * 1e6);
    auto VertexEnergyh4 = new TH1D("vertexEnergy4", "Vertext Energy of total", 300, 0, 0.15e-3 * 1e6);
    auto angle1 = new TH1D("angle1", "Angle with x axes of elastic", 100, 0, 2*TMath::Pi());
    auto angle2 = new TH1D("angle2", "Angle with x axes rediff", 100, 0, 2*TMath::Pi());
    auto angle3 = new TH1D("angle3", "Angle with x axes true secondary", 100, 0, 2*TMath::Pi());
    auto angle4 = new TH1D("angle4", "Angle with x axes total", 100, 0, 2*TMath::Pi());
    auto ff = new TFile("TrackAndType.root", "READ");
    TTree * mytr = nullptr;
    mytr = (TTree * )ff->Get("trackType");

    // new variable to fill in new TTree
    int newtrackID , newparentID, newType;
    double newposX , newposY , newposZ , newdelX , newdelY , newdelZ , newEnergy , newVertexEnergy, angle;

    // 创建新的root问夹和TTree用于存储处理后的数据
    mytr->SetBranchAddress("trackID", &newtrackID);
    mytr->SetBranchAddress("ParentID", &newparentID);
    mytr->SetBranchAddress("VertexProcessType", &newType);
    mytr->SetBranchAddress("positionX", &newposX);
    mytr->SetBranchAddress("positionY", &newposY);
    mytr->SetBranchAddress("positionZ", &newposZ);
    mytr->SetBranchAddress("DeltaX", &newdelX);
    mytr->SetBranchAddress("DeltaY", &newdelY);
    mytr->SetBranchAddress("DeltaZ", &newdelZ);
    mytr->SetBranchAddress("Energy", &newEnergy);
    mytr->SetBranchAddress("VertexEnergy", &newVertexEnergy);
    mytr->SetBranchAddress("Angle", &angle);

    size_t TotalEntries = mytr->GetEntries();
    for (size_t row = 0; row < TotalEntries; ++row)
    {
        mytr->GetEntry(row);
        if (newType == 0)
        {
            deltaZh1->Fill(newdelZ * 1e3); deltaZh1->SetFillColor(kRed);
            deltaZh1->GetXaxis()->SetTitle("Length/um");
            energyh1->Fill(newEnergy * 1e6); energyh1->SetFillColor(kRed);
            energyh1->GetXaxis()->SetTitle("energy/eV");
            VertexEnergyh1->Fill(newVertexEnergy*1e6); VertexEnergyh1->SetFillColor(kRed);
            VertexEnergyh1->GetXaxis()->SetTitle("energy/eV");
            angle1->Fill(angle); angle1->SetFillColor(kRed);
            angle1->GetXaxis()->SetTitle("rad");
        }
        else if(newType == 1)
        {
            deltaZh2->Fill(newdelZ * 1e3); deltaZh2->SetFillColor(kBlue);
            deltaZh2->GetXaxis()->SetTitle("Length/um");
            energyh2->Fill(newEnergy * 1e6); energyh2->SetFillColor(kBlue);
            energyh2->GetXaxis()->SetTitle("energy/eV");
            VertexEnergyh2->Fill(newVertexEnergy * 1e6); VertexEnergyh2->SetFillColor(kBlue);
            VertexEnergyh2->GetXaxis()->SetTitle("energy/eV");
            angle2->Fill(angle); angle2->SetFillColor(kBlue);
            angle2->GetXaxis()->SetTitle("rad");
        }
        else if(newType == 2)
        {
            deltaZh3->Fill(newdelZ * 1e3); deltaZh3->SetFillColor(kGreen);
            deltaZh3->GetXaxis()->SetTitle("Length/um");
            energyh3->Fill(newEnergy * 1e6); energyh3->SetFillColor(kGreen);
            energyh3->GetXaxis()->SetTitle("energy/eV");
            VertexEnergyh3->Fill(newVertexEnergy * 1e6); VertexEnergyh3->SetFillColor(kGreen);
            VertexEnergyh3->GetXaxis()->SetTitle("energy/eV");
            angle3->Fill(angle); angle3->SetFillColor(kGreen);
            angle3->GetXaxis()->SetTitle("rad");
        }
        else
            continue;

    }

    auto hs_delta = new THStack("hs_delta", "delta Z histgram stack");
    auto hs_energy = new THStack("hs_energy", "energy of simulator");
    auto hs_vertex = new THStack("hs_vertex", "vertex energy");
    auto hs_angle = new THStack("hs_angle", "angle distribution of track");
    hs_delta->Add(deltaZh1); hs_delta->Add(deltaZh2); hs_delta->Add(deltaZh3);
    hs_energy->Add(energyh1);  hs_energy->Add(energyh2); hs_energy->Add(energyh3); 
    hs_vertex->Add(VertexEnergyh1); hs_vertex->Add(VertexEnergyh2); hs_vertex->Add(VertexEnergyh3);
    hs_angle->Add(angle1); hs_angle->Add(angle2); hs_angle->Add(angle3);

    gStyle->SetOptFit(1111);



    auto cav1 = new TCanvas("cav1", "delta Z Track infomation", 800, 800);
    cav1->Divide(2, 2);
    cav1->cd(1);
    auto gaus_deltaz1 = new TF1("gaus_deltaz1", "gaus(0)+gaus(3)", -40, 100);
    gaus_deltaz1->SetLineColor(kBlack); gaus_deltaz1->SetParameters(1892, 3.8, 7, 200, 12, 15);
    deltaZh1->Fit("gaus_deltaz1", "R");
    deltaZh1->Draw();
    cav1->cd(2);
    // landau fit not good
    // auto landau_deltaz2 = new TF1("landau_deltaz2", "[0]*TMath::Landau(x, [1], [2])", -40, 120);
    // landau_deltaz2->SetLineColor(kBlack); landau_deltaz2->SetParameters(5e3, 13, 7);
    // deltaZh2->Fit("landau_deltaz2", "R");
    // step fun failed
    auto gaus_deltaz2 = new TF1("gaus_deltaz2", "gaus(0)+gaus(3)", -30, 120);
    gaus_deltaz2->SetLineColor(kBlack); gaus_deltaz2->SetParameters(817, 6, 7.6, 90, 22, 18);
    deltaZh2->Fit("gaus_deltaz2", "R");
    deltaZh2->Draw();
    cav1->cd(3);
    auto landau_deltaz3 = new TF1("landau_deltaz3","[0]*TMath::Landau(x, [1], [2])", -40, 120);
    landau_deltaz3->SetLineColor(kBlack); landau_deltaz3->SetParameters(5e3, 13, 7);
    deltaZh3->Fit("landau_deltaz3", "R");
    // auto gaus_deltaz3 = new TF1("gaus_deltaz3", "gaus(0)+gaus(3)", -40, 120);
    // gaus_deltaz3->SetLineColor(kBlack); gaus_deltaz3->SetParameters(852, 16, 9, 210, 42, 19);
    // deltaZh3->Fit("gaus_deltaz3", "R");
    deltaZh3->Draw();
    cav1->cd(4);
    deltaZh4->Add(deltaZh2);
    deltaZh4->Add(deltaZh1);
    deltaZh4->Add(deltaZh3);
    deltaZh4->SetFillColor(kMagenta);
    auto gaus_deltaz4 = new TF1("gaus_deltaz4", "gaus(0)+gaus(3)", -40, 120);
    gaus_deltaz4->SetLineColor(kBlack); gaus_deltaz4->SetParameters(3156, 7, 8, 500, 28, 20);
    deltaZh4->Fit("gaus_deltaz4", "R");
    deltaZh4->Draw();
    cav1->SaveAs("deltaZ.svg");
    // hs_delta->Draw();

    auto cav2 = new TCanvas("cav2", "colliction energy Track infomation", 800, 800);
    cav2->Divide(2, 2);
    cav2->cd(1);
    auto gaus_energy1 = new TF1("gaus_energy1", "gaus(0)+gaus(3)", 0, 120);
    gaus_energy1->SetLineColor(kBlack); gaus_energy1->SetParameters(1833, 23, 7.6, 160,30, 30);
    energyh1->Fit("gaus_energy1", "R");
    energyh1->Draw();
    cav2->cd(2);
    auto gaus_energy2 = new TF1("gaus_energy2", "gaus(0)+gaus(3)", 0, 120);
    gaus_energy2->SetLineColor(kBlack); gaus_energy2->SetParameters(1000, 18, 5, 200, 35, 11);
    energyh2->Fit("gaus_energy2", "R");
    energyh2->Draw();
    cav2->cd(3);
    auto gaus_energy3 = new TF1("gaus_energy3", "gaus(0)+gaus(3)", 0, 120);
    gaus_energy3->SetLineColor(kBlack); gaus_energy3->SetParameters(1072, 20, 6.5, 230, 40, 17);
    energyh3->Fit("gaus_energy3", "R");
    energyh3->DrawClone();
    cav2->cd(4);
    energyh4->Add(energyh2);
    energyh4->Add(energyh1);
    energyh4->Add(energyh3);
    energyh4->SetFillColor(kMagenta);
    auto gaus_energy4 = new TF1("gaus_energy4", "gaus(0)+gaus(3)", 0, 120);
    gaus_energy4->SetLineColor(kBlack); gaus_energy4->SetParameters(3800, 19, 6.5, 763, 36.7, 13.2);
    energyh4->Fit("gaus_energy4", "R");
    energyh4->Draw();
    cav2->SaveAs("energy.svg");
    // hs_energy->Draw();

    auto cav3 = new TCanvas("cav3", "Vertex Energy Track infomation", 800, 800);
    cav3->Divide(2, 2);
    cav3->cd(1);
    auto gaus_vertex1 = new TF1("gaus_vertex1", "gaus(0)+gaus(3)", 0, 120);
    gaus_vertex1->SetLineColor(kBlack); gaus_vertex1->SetParameters(5e3, 13, 7, 200, 30, 20);
    VertexEnergyh1->Fit("gaus_vertex1", "R");
    VertexEnergyh1->Draw();
    cav3->cd(2);
    auto gaus_vertex2 = new TF1("gaus_vertex2", "gaus(0)+gaus(3)", 0, 120);
    gaus_vertex2->SetLineColor(kBlack); gaus_vertex2->SetParameters(5e3, 13, 7, 100, 20, 20);
    VertexEnergyh2->Fit("gaus_vertex2", "R");
    VertexEnergyh2->Draw();
    cav3->cd(3);
    auto true_energy = new TF1("true_energy", "[0]*TMath::Power(x, [1]-1)*TMath::Exp(-x/[2])", 0, 30);
    true_energy->SetLineColor(kBlack); true_energy->SetParameters(9000, 2, 1);
    VertexEnergyh3->Fit("true_energy", "R");
    VertexEnergyh3->DrawClone();
    cav3->cd(4);
    auto total_vertexenergy = new TF1("total_vertexenergy", "[0]*TMath::Power(x, [1]-1)*TMath::Exp(-x/[2])+gaus(3)+gaus(6)", 0, 100);
    total_vertexenergy->SetLineColor(kBlack); total_vertexenergy->SetParameters(7700, 2.7, 1.3, 2200, 15, 7, 580, 10, 21);
    VertexEnergyh4->Add(VertexEnergyh2);
    VertexEnergyh4->Add(VertexEnergyh1);
    VertexEnergyh4->Add(VertexEnergyh3);
    VertexEnergyh4->Fit("total_vertexenergy", "R");
    VertexEnergyh4->SetFillColor(kMagenta);
    VertexEnergyh4->Draw();
    cav3->SaveAs("VertexEnergy.svg");
    // hs_vertex->Draw();



    auto cav4 = new TCanvas("cav4", "angle Track infomation", 800, 800);
    cav4->Divide(2, 2);
    cav4->cd(1);
    angle1->Draw();
    cav4->cd(2);
    angle2->Draw();
    cav4->cd(3);
    angle3->DrawClone();
    cav4->cd(4);
    auto angle_distribution4 = new TF1("angle_distribution4", "[0]*x*x+[1]*x +[2]", 0, TMath::Pi());
    angle_distribution4->SetLineColor(kBlack); angle_distribution4->SetParameters(10, 100, 1000);
    angle4->Add(angle2);
    angle4->Add(angle1);
    angle4->Add(angle3);
    angle4->Fit("angle_distribution4", "R");
    angle4->SetFillColor(kMagenta);
    angle4->Draw();
    cav4->SaveAs("angle.svg");
    // hs_angle->Draw();
    return 0;
}

int main()
{
    TrackType();
    // DrawHistStack();
    return 0;
}
