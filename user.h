#pragma once
#include <iostream>
#include "database.h"
using namespace std;

class User
{
protected:
	string username;
	string password;
	string role; // 用户角色
public:
	Database db;
	
	User(string uname, string upass, string urole = "student");
	bool login(string role); // 修改login方法，接收角色参数
	string getRole(); // 获取角色
	string print();
};

