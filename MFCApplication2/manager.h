#pragma once
#include "user.h"
#include "student.h"
class Manager : public User
{
public:
	Manager(string mname, string mpass);
	void AddStudent(Student* s);

};

