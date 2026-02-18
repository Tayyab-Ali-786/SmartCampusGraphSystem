#include<iostream>
#include<string>
#include<vector>
#include<list>
#include"Door.h"
using namespace std;
struct Graph_Edge {
	string destination_name;
	int weight;
	Graph_Edge(string, int);
};
struct Graph_Node {
	string location_name;
	list<Graph_Edge>l;
	Graph_Node(string);
	Door d;
};
class Campus_Graph{
	
public:
	vector<Graph_Node>v;
	void set_locations();
	void set_edges();
	void build_graph();
	void display_graph();
	void set_Doors();
	int get_location_index(string);
	void check_euler_path();
	bool checkHamiltonianPath();
	bool solveHamiltonian(int curr_idx, vector<bool>& visited, int count, vector<string>& path);
	void findShortestPath(string startNode, string endNode);
	void calculateMST();

};