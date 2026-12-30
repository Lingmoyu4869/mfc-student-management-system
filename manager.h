#pragma once
#include "user.h"
#include "student.h"
class Manager : public User
{
public:
	Manager(string mname, string mpass, string role);
	void AddStudent(Student* s);

};

