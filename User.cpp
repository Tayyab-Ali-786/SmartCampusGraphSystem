#include "User.h"
#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
#include <cstring>

using namespace std;

// Default Constructor
User::User() {
	User_id = 0;
	name = "";
	role = "";
	password = "";
}

// Parameterized Constructor
User::User(int u_id, string n, string r, string pass) {
	User_id = u_id;
	name = n;
	role = r;
	password = pass;
}

// Getters
int User::get_id() { return User_id; }
string User::get_name() { return name; }
string User::get_role() { return role; }
string User::get_password() { return password; }

// Save Data (Raw Password)
void User::save_data_to_file() {
	ofstream file("users.txt", ios::app);
	if (!file) {
		cout << "Error! Can't open users.txt" << endl;
		return;
	}
	// Saving raw password directly to file
	file << User_id << " " << name << " " << role << " " << password << endl;
}

// Validation Logic
bool User::validate_pass(string pass) {
	bool lower = false, upper = false, num = false, special_char = false;
	int len = pass.length();

	if (len < 8 || len > 16) {
		cout << "Password length criteria not fulfilled (8-16 chars)\n";
		return false;
	}

	for (int i = 0; i < len; i++) {
		char c = pass[i];
		if (c >= 'A' && c <= 'Z') upper = true;
		else if (c >= 'a' && c <= 'z') lower = true;
		else if (c >= '0' && c <= '9') num = true;
		else if (ispunct(c)) special_char = true;
	}

	if (upper && lower && special_char && num) return true;

	cout << "Password criteria not fulfilled (Need Upper, Lower, Digit, Symbol)" << endl;
	return false;
}

// Input Wrapper
bool User::take_input() {
	string pass;
	cout << "Enter user id: "; cin >> User_id;
	cout << "Enter user name: "; cin >> name;
	cout << "Enter user role: "; cin >> role;

	while (true) {
		cout << "Enter password: "; cin >> pass;
		if (validate_pass(pass)) break;
	}

	password = pass; // Store raw password
	save_data_to_file();
	return true;
}