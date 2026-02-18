#pragma once
#include<string>
#include"User.h"
using namespace std;
class Door {
public:
	int access_level;
	int Door_id;
	string location;
	string type;
	Door();
	Door(int,int, string, string);
	void Access(User*obj);
};