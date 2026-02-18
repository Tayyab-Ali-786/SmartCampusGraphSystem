#include"CampusGraph.h"
#include<fstream>
#include<sstream>
#include<iostream>
#include <queue>   
#include <climits> // For INT_MAX (infinity)
Graph_Edge::Graph_Edge(string s, int i) {
	destination_name = s;
	weight = i;
}
Graph_Node::Graph_Node(string s) {
	location_name = s;
}
//this is a helper function that searches and returns the index of location to be found in the vector
//was not using this before and that resulted in some messy assignment of locations and edges in the graph 
//did help alot :D
int Campus_Graph::get_location_index(string s) {
	for (int i = 0; i < v.size(); i++)
	{
		if (v[i].location_name == s) {

			return i;
		}
	}
	return -1;
}
void Campus_Graph::set_locations() {
	//this function opens the location_Names txt file to read the names of the locations and to assign them to the vector of our graph
	//basically something like this
	
	// vector v
	//    |
	//    v
	// ---------
	//| Maingate|            <------ v.push_back(newnode) , where newnode----> Maingate
	// ---------

	//this vector grows downword 

	ifstream file("Location_Names.txt");
	if (!file) {
		cout << "cant open Location_Names.txt " << endl;
		return;
	}
	string s;
	while (getline(file, s)) {
		if (!s.empty()) {
			Graph_Node new_node(s);
			v.push_back(new_node);

		}
	}
	file.close();
}
void Campus_Graph::set_edges() {


	//this function opens the Edges.txt file to read the names of the Edges and the weights to push in our list of the current vector we are accessing 
	//basically something like this

	// vector v
	//    |
	//    v
	// ---------  100m  ----------  
	//| Maingate| -->  |   lab1   |         v[i].l.push_back(newedge) , where newedge ---> lab1 100   (in the text file)
	// ---------        ---------- 

	//this list of each vector grows to the right  


	ifstream file("Edges.txt");
	if (!file) {
		cout << "cant open Edges.txt " << endl;
		return;
	}
	
	for (int i = 0; i < v.size(); i++)
	{
		string s;
		getline(file, s);
		if (s.empty()) {
			continue;
		}
			int w;
			stringstream ss(s);
			//string is used so i can read the name of the destination  and the weight to reach it and assign those to the the edge 
			
			while (ss >> s >> w) {
				int loc_ind = get_location_index(s);
				if (loc_ind == -1) {
					
					//the above check makes sure wrong edges are skipped from the data file 

					cout << "skipping the edge from " << v[i].location_name << " to wrong edge ( " << s << " ) in the data text file" << endl;
					continue;
				}
				else if (v[i].location_name == s) {
					w = 0;
				}
				 
					Graph_Edge newedge(s, w);
					v[i].l.push_back(newedge);
				
			}
	}
	file.close();
}

void Campus_Graph::build_graph() {
 // basically a final wrapper function to build the graph
	set_locations();
	set_edges();
	set_Doors();
}



void Campus_Graph::display_graph() {
	// a function to disply our graph
	cout << "\n---------------- CAMPUS MAP ----------------\n";

	for (int i = 0; i < v.size(); i++)
	{
		cout << "[ " << v[i].location_name << " ]";

		for (const auto& edge : v[i].l) {

			cout << " --> " << edge.destination_name << " (" << edge.weight << "m)";
		}

		cout << endl;
	}
	cout << "--------------------------------------------\n";
}
 
void Campus_Graph::set_Doors() {
	// this function uses the get_location_index to assign doors to each location and this was where i decided that i needed that function to assign doors and this made me check 
	//  my edges assignment which was not working well
	// basically this reads from Doors.txt the name of location, its door type and its door id (only of the doors that exist in the vector of locations) 
	// if they dont it just reports an error in the data file and skips the door 
	ifstream file("Doors.txt");
	string s;
	int i;
	int a_l;
	string t, l;
	while (getline(file, s)) {
		if (s.empty()) {
			continue;
		}
		stringstream ss(s);
		ss >> l >> i >> t>>a_l;
		int loc_index = get_location_index(l);
		if (loc_index == -1) {
			cout << l << " Location doesn't exist in the text file " << endl;
		}
		v[loc_index].d = Door(i,a_l, l, t);
	}
	file.close();
}

void Campus_Graph::check_euler_path() {
	int odd_degree_vertices_count = 0;
	for (int i = 0; i < v.size(); i++)
	{
		if (v[i].l.size() % 2 != 0) {
			odd_degree_vertices_count++;
		}
		if (odd_degree_vertices_count > 2) {
			cout << "Eular Path Not Possible " << endl;
			return;
		}
	}
	if (odd_degree_vertices_count == 0 || odd_degree_vertices_count == 2) {
		cout << "Eular Path exists " << endl;
		return;
	}
}
bool Campus_Graph::solveHamiltonian(int curr_idx, vector<bool>& visited, int count, vector<string>& path) {
	// BASE CASE: If visited count equals total rooms it exists
	if (count == v.size()) {
		return true;
	}

	// Loop through neighbors of the current node
	for (const auto& edge : v[curr_idx].l) {
		string neighborName = edge.destination_name;
		int neighborIdx = get_location_index(neighborName);

		// If neighbor is valid and NOT visited yet
		if (neighborIdx != -1 && !visited[neighborIdx]) {

			// 1. Choose
			visited[neighborIdx] = true;
			path.push_back(neighborName);

			// 2. Explore (Recurse)
			if (solveHamiltonian(neighborIdx, visited, count + 1, path)) {
				return true;
			}

			// 3. Un-Choose (Backtrack) -> This happens if we hit a dead end
			visited[neighborIdx] = false;
			path.pop_back();
		}
	}
	return false;
}
bool Campus_Graph::checkHamiltonianPath() {
	// We try starting the path from EVERY possible room to see if any work
	for (int startNode = 0; startNode < v.size(); startNode++) {

		vector<bool> visited(v.size(), false);
		vector<string> path;

		// Start the recursion
		visited[startNode] = true;
		path.push_back(v[startNode].location_name);

		if (solveHamiltonian(startNode, visited, 1, path)) {
			// IF FOUND: Print the path
			cout << "\n[Hamiltonian Analysis] Path Found (Visits every room once):\n   START";
			for (string loc : path) {
				cout << " -> " << loc;
			}
			cout << "\n";
			return true;
		}
	}
	return false;
}


void Campus_Graph::findShortestPath(string startNode, string endNode) {
	int startIdx = get_location_index(startNode);
	int endIdx = get_location_index(endNode);

	if (startIdx == -1 || endIdx == -1) {
		cout << "Error: Start or End location does not exist.\n";
		return;
	}

	// 1. Setup Distances
	// We start assuming every place is infinitely far away
	vector<int> distances(v.size(), INT_MAX);
	vector<int> parent(v.size(), -1); // To track the actual path

	// The start node is 0 distance from itself
	distances[startIdx] = 0;

	// 2. Priority Queue: Stores pairs of {Distance, NodeIndex}
	// It always sorts so the smallest distance is on top!
	priority_queue< pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pq;
	pq.push({ 0, startIdx });

	while (!pq.empty()) {
		// Get the node with the smallest known distance
		int currentDist = pq.top().first;
		int currentIdx = pq.top().second;
		pq.pop();

		// If we found a shorter way to this node already, skip this old info
		if (currentDist > distances[currentIdx]) continue;

		// Stop if we reached the destination (Optional optimization)
		if (currentIdx == endIdx) break;

		// Check all neighbors
		for (const auto& edge : v[currentIdx].l) {
			int neighborIdx = get_location_index(edge.destination_name);
			int weight = edge.weight;

			if (neighborIdx != -1) {
				// RELAXATION STEP:
				// If going through 'current' is shorter than the old way to 'neighbor'
				if (distances[currentIdx] + weight < distances[neighborIdx]) {

					distances[neighborIdx] = distances[currentIdx] + weight;
					parent[neighborIdx] = currentIdx; // Record path

					pq.push({ distances[neighborIdx], neighborIdx });
				}
			}
		}
	}

	// 3. Output Results
	if (distances[endIdx] == INT_MAX) {
		cout << "\nPath not found from " << startNode << " to " << endNode << endl;
	}
	else {
		cout << "\nShortest Path from " << startNode << " to " << endNode << ":\n";
		cout << "Total Distance: " << distances[endIdx] << "m\n";
		cout << "Route: ";

		// Reconstruct path backwards from parent array
		vector<string> path;
		for (int curr = endIdx; curr != -1; curr = parent[curr]) {
			path.push_back(v[curr].location_name);
		}

		// Print it
		for (int i = path.size() - 1; i >= 0; i--) {
			cout << path[i] << (i > 0 ? " -> " : "");
		}
		cout << endl;
	}
}


void Campus_Graph::calculateMST() {
	int n = v.size();
	if (n == 0) return;

	// Vectors to keep track of MST state
	vector<int> key(n, INT_MAX);   // Min weight to connect this node to MST
	vector<bool> inMST(n, false);  // Is this node included yet?
	vector<int> parent(n, -1);     // Who connected this node?

	// Start with the first node (Index 0)
	key[0] = 0;
	parent[0] = -1;

	// Priority Queue: {Weight, NodeIndex}
	priority_queue< pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pq;
	pq.push({ 0, 0 });

	while (!pq.empty()) {
		int u = pq.top().second;
		pq.pop();

		if (inMST[u]) continue; // Skip if already added
		inMST[u] = true;        // Mark as included

		// Check all neighbors
		for (const auto& edge : v[u].l) {
			int neighborIdx = get_location_index(edge.destination_name);
			int weight = edge.weight;

			// If neighbor is NOT in MST and this edge is cheaper than current best
			if (neighborIdx != -1 && !inMST[neighborIdx] && weight < key[neighborIdx]) {
				key[neighborIdx] = weight;
				pq.push({ key[neighborIdx], neighborIdx });
				parent[neighborIdx] = u;
			}
		}
	}

	// Output the MST
	cout << "\n=== Minimum Spanning Tree ===\n";
	int totalCost = 0;
	for (int i = 1; i < n; i++) {
		if (parent[i] != -1) {
			cout << v[parent[i]].location_name << " -- " << v[i].location_name
				<< "  [Cost: " << key[i] << "]\n";
			totalCost += key[i];
		}
	}
	cout << "Total Cable Length Needed: " << totalCost << "m\n";
	cout << "=================================================\n";
}