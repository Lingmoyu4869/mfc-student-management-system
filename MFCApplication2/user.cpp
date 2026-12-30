#include "pch.h"
#include "user.h"

User::User(string uname, string upass) :username(uname), password(upass) {

}

bool User::login() {
	return db.queryByNameAndPass(username,password);
}

string User::print() {
	return username;
}