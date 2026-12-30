#pragma once
#include<iostream>
using namespace std;
class Student
{
private:
	string name;
	string id;
	string sex;
	int age;
	string major;
public:
	friend class Manager;
	Student(string sname, string sid, string ssex, int sage, string smajor);
	
};

