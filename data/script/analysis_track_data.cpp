#include <iostream>
#include "TCanvas.h"
#include <vector>
#include "TH1.h"
#include "TTree.h"
#include "TFile.h"
#include "TString.h"
#include "TSystem.h"
#include "TChain.h"
#include "TMath.h"
#include "Math/LorentzVector.h"
#include "Math/PxPyPzE4D.h"
#include "Math/Vector4D.h"
#include <map>

using namespace std;
typedef ROOT::Math::XYZTVector Fv;
typedef vector<Fv> vFv;
typedef vector<int> vint;
typedef vector<double> vdbl;
const double MassOfElectron = 0.51099895000e6; //eV Unite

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

// int main()
// {
// 	analysis_track();
//     return 0;
// }
