#include<iostream>
using namespace std;
int graph(string filename)
{
	const char * name = filename.c_str();
	auto gr = new TGraph(name,"%lg %lg");
	gr->Draw();
	return 0;
}
