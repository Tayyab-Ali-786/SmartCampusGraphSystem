#pragma once
#include <string>
#include <iostream>
using namespace std;

class User {
private:
	int User_id;
	string name;
	string role;
	string password; // Now storing plain text password

public:
	User();
	User(int u_id, string n, string r, string pass);

	// Getters
	int get_id();
	string get_name();
	string get_role();
	string get_password(); // New getter

	// File Operations
	void save_data_to_file();

	// Input & Validation
	bool take_input();
	bool validate_pass(string s);
};