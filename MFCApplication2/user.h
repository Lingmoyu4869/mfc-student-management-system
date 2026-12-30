#pragma once
#include <iostream>
#include "database.h"
using namespace std;

class User
{
protected:
	string username;
	string password;
public:
	Database db;
	User(string uname, string upass);
	bool login();
	string print();
};

