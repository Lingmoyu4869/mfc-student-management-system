#include "pch.h"
#include "manager.h"
#include <string>

Manager::Manager(string mname, string mpass):User(mname,mpass) {

}

void Manager::AddStudent(Student* s) {
	db.insertStudent(s->name, s->id, s->sex, to_string(s->age), s->major);
}