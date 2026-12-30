#pragma once
#include <iostream>
#include <mysql.h>
#include <vector>
#include "student.h"
using namespace std;
/// <summary>
/// book:id, name, author, publisher, isbn, price, pubdate
/// manage:mid, username, password
/// 
/// </summary>
class Database
{
private:
	bool _state; //链接状态
	MYSQL* _conn; //数据库链接
	vector<MYSQL_FIELD*> fd; //字段列数
	vector<string> _field; //列名
	MYSQL_RES* _res;
	MYSQL_ROW _column;
	
public:
	Database();
	bool connect();
	string queryall(string const tablename);
	int getTableField(string const tablename);
	string mapRoleToDbValue(CString roleStr);

	bool queryByNameAndPass(string const name, string const pass, string role);
	bool insertUser(string const name, string const pass, string role);
	bool insertStudent(string name, string id, string sex, string age, string major);

	//根据学号和姓名查询学生信息
	Student* SearchStuByNameAndId(string name, string id);

	//通过学生编号删除学生信息
	bool DelById(string id);

	bool UpdateStudent(string id, string name, string sex, int age, string major);
	Student* SearchStuById(string id);

	~Database();
};

