#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include "User.h"
#include "CampusGraph.h"
#include "Door.h"

using namespace std;

int main() {
	// 1. Setup the Campus
	// This loads Locations.txt, Edges.txt, and Doors.txt
	Campus_Graph campus;
	campus.build_graph();

	// 2. Simple User Session Variables
	User currentUser;        // Holds the logged-in user's data
	bool isLoggedIn = false; // Tracks if someone is logged in

	while (true) {
		system("cls"); // Clears the screen for a clean menu
		cout << "\n==============================\n";
		cout << "   SMART CAMPUS SYSTEM (C++)\n";
		cout << "==============================\n";

		if (isLoggedIn) {
			cout << "Logged in as: " << currentUser.get_name()
				<< " (" << currentUser.get_role() << ")\n";
		}
		else {
			cout << "Status: Guest (Not Logged In)\n";
		}
		cout << "------------------------------\n";
		cout << "1. Register New User\n";
		cout << "2. Login\n";
		cout << "3. Access a Room (Security Check)\n";
		cout << "4. View Campus Map\n";
		cout << "5. Find Shortest Path (Dijkstra)\n";
		cout << "6. View Cable Layout (MST)\n";
		cout << "7. Check Patrol Routes (Euler/Hamiltonian)\n";
		cout << "8. Exit\n";
		cout << "Choice: ";

		int choice;
		cin >> choice;

		// --- OPTION 1: REGISTER ---
		if (choice == 1) {
			User temp;
			// take_input() handles input validation and saving to users.txt
			if (temp.take_input()) {
				cout << "Registration Successful! User saved to users.txt.\n";
			}
		}

		// --- OPTION 2: LOGIN ---
		else if (choice == 2) {
			int input_id;
			string input_pass;

			cout << "Enter User ID: "; cin >> input_id;
			cout << "Enter Password: "; cin >> input_pass;

			// Open the file to verify credentials
			ifstream file("users.txt");
			if (!file) {
				cout << "Error: User database (users.txt) not found.\n";
				system("pause");
				continue;
			}

			int file_id;
			string name, role, file_pass;
			bool found = false;

			// Read format: ID Name Role Password (String)
			// This loops through every line in the file
			while (file >> file_id >> name >> role >> file_pass) {
				// CHECK: Do BOTH the ID and Password match?
				if (file_id == input_id && file_pass == input_pass) {
					// SUCCESS! Load data into our session variable
					currentUser = User(file_id, name, role, file_pass);
					isLoggedIn = true;
					found = true;
					cout << "Login Successful! Welcome, " << name << endl;
					break; // Stop searching once found
				}
			}
			file.close();

			if (!found) {
				cout << "Login Failed. Invalid ID or Password.\n";
			}
		}

		// --- OPTION 3: ACCESS ROOM ---
		else if (choice == 3) {
			if (!isLoggedIn) {
				cout << "[!] Access Denied. Please Login First.\n";
				system("pause");
				continue;
			}

			string locName;
			cout << "Enter Location Name to visit (e.g., Lab1): ";
			cin >> locName;

			bool foundLoc = false;

			// Search the public vector 'v' for the location
			for (int i = 0; i < campus.v.size(); i++) {
				if (campus.v[i].location_name == locName) {
					foundLoc = true;

					// Check if a door exists (ID is not -1)
					if (campus.v[i].d.Door_id != -1) {
						// Pass the address of our currentUser variable to check access
						campus.v[i].d.Access(&currentUser);
					}
					else {
						cout << "Location '" << locName << "' is Open Access (No Door).\n";
					}
					break;
				}
			}
			if (!foundLoc) cout << "Location '" << locName << "' not found on campus.\n";
		}

		// --- OPTION 4: MAP ---
		else if (choice == 4) {
			campus.display_graph();
		}

		// --- OPTION 5: DIJKSTRA (Shortest Path) ---
		else if (choice == 5) {
			string start, end;
			cout << "Enter Start Location: "; cin >> start;
			cout << "Enter End Location: "; cin >> end;

			// Calls the function in CampusGraph.cpp
			campus.findShortestPath(start, end);
		}

		// --- OPTION 6: PRIM (MST) ---
		else if (choice == 6) {
			campus.calculateMST();
		}

		// --- OPTION 7: TRAVERSALS (Euler/Hamiltonian) ---
		else if (choice == 7) {
			cout << "\n--- Analyzing Security Patrol Route (Euler) ---\n";
			campus.check_euler_path();

			cout << "\n--- Analyzing Maintenance Route (Hamiltonian) ---\n";
			campus.checkHamiltonianPath();
		}

		// --- OPTION 8: EXIT ---
		else if (choice == 8) {
			cout << "Exiting System...\n";
			break;
		}

		cout << endl;
		system("pause"); // Pause so you can read the output before CLS
	}

	return 0;
}