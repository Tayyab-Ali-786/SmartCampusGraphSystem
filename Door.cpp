#include<iostream>
#include"CampusGraph.h"
#include<fstream>
#include<iostream>
#include<sstream>
#include"User.h"
using namespace std;

Door::Door() {
	//default constructor

	Door_id = 0;
	location = "";
	type = "";
	access_level = 0;
}
Door::Door(int id,int al,string loc,string t) {
	//paramerized constructor
	Door_id = id;
	location = loc;
	type = t;
	access_level = al;
}
void  Door::Access(User*obj) {
	//open log files to make a record of accesses
	ofstream file("AccessLog.txt",ios::app);
	if (!file) {
		cout << "cant open Access Log" << endl;
	}
	//this function handles all the access
	string s = obj->get_role();// we take the role of the user 
	for (int i = 0; i < s.size(); i++) {
		s[i]=tolower(s[i]);// we convert it to a standard lower case to compare with our conditions 
	}
	if (s == "admin"||s=="guard") {//admin and guard can access any door any time 
		cout << "Access Granted " << endl;
		return;
	}
	// anyone else then above 2 need to enter the time they wish to access door
	cout << "enter time in military format (0-23)H" << endl;
	cout << "enter hours " << endl;
	int H;
	cin >> H;
	if (H < 0 || H>23) {
		cout << "invalid input of hours " << endl;
	}
	cout << "enter minutes " << endl;
	int m;
	cin >> m;
	if (m < 0 || m>59) {
		cout << "enter invalid input of minutes " << endl;
	}
	//if its a student with a level 1 door and university timings of 8am-6pm grant access,else deny it
	if (s == "student") {
		
		if (access_level > 1) {
			file << obj->get_name() << obj->get_id()<<" "<< obj->get_role() << " Tried to access "<<location << endl;
			cout << "Access Denied. Students not allowed " << endl;
			return;
		}
		if (H<8||(H>=18&&m>=0))
		{
			file << obj->get_name() << obj->get_id() << " " << obj->get_role() << " Tried to access"<<location<<" in off campus timing  " << endl;
			cout << "Access Denied. Campus is off for students " << endl;
			return;
		}
		else {
			file << obj->get_name() << obj->get_id() << " " << obj->get_role() << " granted access  to" <<location<< endl;

			cout << "Access Granted." << endl;
			return;
		}
	}
	//if its a teacher with a level 2 or less door and university timings of 7am-8pm (adding extended timings as well) grant access,else deny it
	else if (s == "teacher") {
		if (access_level > 2) {
			file << obj->get_name() << obj->get_id() << " " << obj->get_role() << " Tried to access " << location << endl;
			cout << "Access Denied. Teachers not allowed" << endl;
			return;
		}
		if (H < 7 || (H >= 20 && m >= 0))
		{
			file << obj->get_name() << obj->get_id() << " " << obj->get_role() << " Tried to access" << location << " in off campus timing  " << endl;
			cout << "Access Denied. Campus is off for teachers" << endl;
			return;
		}
		else {
			file << obj->get_name() << obj->get_id() << " " << obj->get_role() << " granted access  to" << location << endl;

			cout << "Access Granted." << endl;
			return;
		}
	}
	file.close();
}