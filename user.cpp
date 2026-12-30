#include "pch.h"
#include "user.h"

User::User(string uname, string upass, string urole)
	: username(uname), password(upass), role(urole) {
}

bool User::login(string role) {
	// 只验证用户名、密码和角色是否匹配，不进行权限判断
	return db.queryByNameAndPass(username, password, role);
}
string User::getRole() {
	return role;
}
string User::print() {
	return username;
}