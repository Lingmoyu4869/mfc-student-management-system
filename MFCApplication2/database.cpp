#include "pch.h"
#include "database.h"

Database::Database() : _state(false), _res(nullptr), _column(nullptr) {
	cout << "create database...." << endl;
	_conn = new MYSQL();
}
Database::~Database() {
	cout << "disconncect...." << endl;
}
bool Database::connect() {
	if (_state)
		return false;

	const string ip = "127.0.0.1";
	const string user = "root";
	const string password = "123456";
	const string dbname = "sdb";
	const int port = 3306;

	mysql_init(_conn);
	if (mysql_real_connect(_conn, ip.c_str(), user.c_str(), password.c_str(), dbname.c_str(), port, NULL, 0)) {
		_state = true;
		mysql_set_character_set(_conn, "gbk");
		TRACE("helloworld!!!!!\n");
		return true;
	}
}
int Database::getTableField(string const tablename) {
	if (!_state)
		return -1;
	string sql = "show columns from " + tablename;

	if (mysql_query(_conn, sql.c_str()))
		return -1;

	_res = mysql_store_result(_conn);
	if (_res == nullptr)
		return -1;
	return mysql_affected_rows(_conn);
}

string Database::queryall(string const tablename) {
	if (!_state)
		return "";

	int row = getTableField(tablename);

	string sql = "select * from " + tablename;

	if (mysql_query(_conn, sql.c_str()))
		return "";

	_res = mysql_store_result(_conn);
	if (_res == nullptr)
		return "";

	fd.reserve(row);
	fd.resize(row);

	for (int i = 0; i < row; i++)
		fd[i] = mysql_fetch_field(_res);

	string res = "";
	while (_column = mysql_fetch_row(_res)) {
		for (int i = 0; i < row; i++)
			res += _column[i], res += "\t";
		res += "\n";
	}
	return res;
}


bool Database::queryByNameAndPass(string const name, string const pass) {
	if (!_state)
		return false;

	int row = getTableField("user");

	string sql = "select * from user where username = '" + name + "' and password = '" + pass + "'";
	if (mysql_query(_conn, sql.c_str()))
		return false;
	else {
		_res = mysql_store_result(_conn);
		if (_column = mysql_fetch_row(_res)) {
			return true;
		}
		else {
			return false;
		}
	}
}


bool Database::insertUser(string const name, string const pass) {
	if (!_state)
		return false;

	/*int row = getTableField(tablename);*/

	string sql = "insert into user (username, password) values ('" + name + "','" + pass + "');";
	cout << sql << endl;
	if (mysql_query(_conn, sql.c_str())) {
		cout << "数据添加失败: " << endl;
	}
	else {
		cout << "数据添加成功！" << endl;
	}

}

bool Database::insertStudent(string name, string id, string sex, string age, string major)
{
	if (!_state)
		return false;

	string sql = "insert into student (name, id, sex, age, major) values ('";
	sql = sql + name + "','" + id + "','" + sex + "'," + age + ",'" + major + "');";

	cout << sql;

	if (mysql_query(_conn, sql.c_str())) {
		return false;
	}
	else {
		return true;
	}

	sql = "insert into user (username, password) values ('" + id + "','123');";
	cout << sql;

	if (mysql_query(_conn, sql.c_str())) {
		return false;
	}
	else {
		return true;
	}
}


