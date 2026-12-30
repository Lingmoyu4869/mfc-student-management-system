#pragma once
#include <iostream>
#include <mysql.h>
#include <vector>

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

	bool queryByNameAndPass(string const name, string const pass);
	bool insertUser(string const name, string const pass);
	bool insertStudent(string name, string id, string sex, string age, string major);
	~Database();
};

