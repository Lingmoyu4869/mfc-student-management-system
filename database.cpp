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
	cout << "1. 初始化MySQL连接" << endl;

	if (mysql_real_connect(_conn, ip.c_str(), user.c_str(), password.c_str(), dbname.c_str(), port, NULL, 0)) {
		_state = true;
		mysql_set_character_set(_conn, "gbk");
		cout << "3. 数据库连接成功" << endl;
		TRACE("helloworld!!!!!\n");
		return true;
	}
	else {
		cout << "2. 数据库连接失败，错误信息: " << mysql_error(_conn) << endl;
		return false;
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





string Database::mapRoleToDbValue(CString roleStr) {
	if (roleStr == _T("学生")) return "student";
	if (roleStr == _T("老师")) return "teacher";
	if (roleStr == _T("管理员")) return "admin";
	return "student"; // 默认返回学生
}








bool Database::queryByNameAndPass(string const name, string const pass, string role) {
	if (!_state) {
		cout << "数据库未连接，登录验证失败" << endl;
		return false;
	}

	int row = getTableField("user");
	cout << "获取user表字段数: " << row << endl;

	string sql = "select * from user where username = '" + name + "' and password = '" + pass + "' and role = '" + role + "'";
	cout << "执行SQL: " << sql << endl;

	if (mysql_query(_conn, sql.c_str())) {
		cout << "SQL查询失败，错误信息: " << mysql_error(_conn) << endl;
		return false;
	}
	else {
		_res = mysql_store_result(_conn);
		if (_res == nullptr) {
			cout << "获取查询结果失败，错误信息: " << mysql_error(_conn) << endl;
			return false;
		}

		if (_column = mysql_fetch_row(_res)) {
			cout << "找到匹配用户" << endl;
			return true;
		}
		else {
			cout << "未找到匹配用户" << endl;
			return false;
		}
	}
}

bool Database::insertUser(string const name, string const pass, string role) {
	cout << "开始注册用户: " << name << endl;
	if (!_state && !connect()) {
		cout << "数据库未连接，注册失败" << endl;
		return false;
	}

	// 创建预处理语句
	MYSQL_STMT* stmt = mysql_stmt_init(_conn);
	if (!stmt) {
		cout << "初始化预处理语句失败: " << mysql_error(_conn) << endl;
		return false;
	}

	// 准备SQL语句
	const char* sql = "INSERT INTO user (username, password, role) VALUES (?, ?, ?)";
	if (mysql_stmt_prepare(stmt, sql, strlen(sql))) {
		cout << "准备预处理语句失败: " << mysql_error(_conn) << endl;
		mysql_stmt_close(stmt);
		return false;
	}

	// 绑定参数
	MYSQL_BIND bind[3] = { 0 };

	// 绑定username
	bind[0].buffer_type = MYSQL_TYPE_STRING;
	bind[0].buffer = (char*)name.c_str();
	bind[0].buffer_length = name.length();

	// 绑定password
	bind[1].buffer_type = MYSQL_TYPE_STRING;
	bind[1].buffer = (char*)pass.c_str();
	bind[1].buffer_length = pass.length();

	// 绑定role
	bind[2].buffer_type = MYSQL_TYPE_STRING;
	bind[2].buffer = (char*)role.c_str();
	bind[2].buffer_length = role.length();

	// 执行绑定
	if (mysql_stmt_bind_param(stmt, bind)) {
		cout << "绑定参数失败: " << mysql_error(_conn) << endl;
		mysql_stmt_close(stmt);
		return false;
	}

	// 执行插入
	if (mysql_stmt_execute(stmt)) {
		cout << "执行插入失败: " << mysql_error(_conn) << endl;
		MessageBoxA(NULL, mysql_error(_conn), "数据库错误", MB_OK | MB_ICONERROR);
		mysql_stmt_close(stmt);
		return false;
	}

	// 获取受影响的行数
	int rows_affected = mysql_stmt_affected_rows(stmt);
	mysql_stmt_close(stmt);

	cout << "插入完成，受影响行数: " << rows_affected << endl;
	return (rows_affected > 0);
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

Student* Database::SearchStuByNameAndId(string name, string id)
{
	connect();
	if (!_state)
		return NULL;

	string sql = "select * from student where( name = '" + name + "'AND id = '" + id + "');";

	if (mysql_query(_conn, sql.c_str())) {
		return NULL;
	}
	//将数据封装返回

	MYSQL_RES* _res;
	MYSQL_ROW _column;

	_res = mysql_store_result(_conn);

	if (_column = mysql_fetch_row(_res)) {
		Student* stu = new Student(string(_column[0]), string(_column[1]), string(_column[2]), atoi(_column[3]), string(_column[4]));
		return stu;
	}
	else {
		return NULL;
	}

}

bool Database::DelById(string id)
{
	if (!_state)
		return false;

	int row = getTableField("user");

	string sql = "delete  from student where id = '" + id + "'";
	if (mysql_query(_conn, sql.c_str()))
		return false;
	else {
		return true;
	}
}

Student* Database::SearchStuById(string id)
{
	connect();
	if (!_state)
		return NULL;

	// 使用预处理语句防止SQL注入
	MYSQL_STMT* stmt = mysql_stmt_init(_conn);
	if (!stmt) {
		return NULL;
	}

	const char* sql = "SELECT * FROM student WHERE id = ?";
	if (mysql_stmt_prepare(stmt, sql, strlen(sql))) {
		mysql_stmt_close(stmt);
		return NULL;
	}

	// 绑定参数
	MYSQL_BIND bind;
	memset(&bind, 0, sizeof(bind));
	bind.buffer_type = MYSQL_TYPE_STRING;
	bind.buffer = (char*)id.c_str();
	bind.buffer_length = id.length();

	if (mysql_stmt_bind_param(stmt, &bind)) {
		mysql_stmt_close(stmt);
		return NULL;
	}

	// 执行查询
	if (mysql_stmt_execute(stmt)) {
		mysql_stmt_close(stmt);
		return NULL;
	}

	// 获取结果集元数据
	MYSQL_RES* res_metadata = mysql_stmt_result_metadata(stmt);
	if (!res_metadata) {
		mysql_stmt_close(stmt);
		return NULL;
	}

	// 绑定结果列
	MYSQL_BIND result_bind[5]; // 假设学生表有5列
	char name[256], stu_id[256], sex[16], major[256];
	int age;

	memset(result_bind, 0, sizeof(result_bind));
	result_bind[0].buffer_type = MYSQL_TYPE_STRING;
	result_bind[0].buffer = name;
	result_bind[0].buffer_length = sizeof(name);

	result_bind[1].buffer_type = MYSQL_TYPE_STRING;
	result_bind[1].buffer = stu_id;
	result_bind[1].buffer_length = sizeof(stu_id);

	result_bind[2].buffer_type = MYSQL_TYPE_STRING;
	result_bind[2].buffer = sex;
	result_bind[2].buffer_length = sizeof(sex);

	result_bind[3].buffer_type = MYSQL_TYPE_LONG;
	result_bind[3].buffer = &age;
	result_bind[3].buffer_length = sizeof(age);

	result_bind[4].buffer_type = MYSQL_TYPE_STRING;
	result_bind[4].buffer = major;
	result_bind[4].buffer_length = sizeof(major);

	if (mysql_stmt_bind_result(stmt, result_bind)) {
		mysql_free_result(res_metadata);
		mysql_stmt_close(stmt);
		return NULL;
	}

	// 获取结果
	Student* stu = NULL;
	if (mysql_stmt_fetch(stmt) == 0) {
		stu = new Student(string(name), string(stu_id), string(sex), age, string(major));
	}

	// 清理资源
	mysql_free_result(res_metadata);
	mysql_stmt_close(stmt);

	return stu;
}


bool Database::UpdateStudent(string id, string name, string sex, int age, string major)
{
	connect();
	if (!_state)
		return false;

	// 使用预处理语句防止SQL注入
	MYSQL_STMT* stmt = mysql_stmt_init(_conn);
	if (!stmt) {
		return false;
	}

	const char* sql = "UPDATE student SET name = ?, sex = ?, age = ?, major = ? WHERE id = ?";
	if (mysql_stmt_prepare(stmt, sql, strlen(sql))) {
		mysql_stmt_close(stmt);
		return false;
	}

	// 绑定参数
	MYSQL_BIND bind[5];
	memset(bind, 0, sizeof(bind));

	// 绑定name
	bind[0].buffer_type = MYSQL_TYPE_STRING;
	bind[0].buffer = (char*)name.c_str();
	bind[0].buffer_length = name.length();

	// 绑定sex
	bind[1].buffer_type = MYSQL_TYPE_STRING;
	bind[1].buffer = (char*)sex.c_str();
	bind[1].buffer_length = sex.length();

	// 绑定age
	bind[2].buffer_type = MYSQL_TYPE_LONG;
	bind[2].buffer = &age;
	bind[2].buffer_length = sizeof(age);

	// 绑定major
	bind[3].buffer_type = MYSQL_TYPE_STRING;
	bind[3].buffer = (char*)major.c_str();
	bind[3].buffer_length = major.length();

	// 绑定id(WHERE条件)
	bind[4].buffer_type = MYSQL_TYPE_STRING;
	bind[4].buffer = (char*)id.c_str();
	bind[4].buffer_length = id.length();

	if (mysql_stmt_bind_param(stmt, bind)) {
		mysql_stmt_close(stmt);
		return false;
	}

	// 执行更新
	if (mysql_stmt_execute(stmt)) {
		mysql_stmt_close(stmt);
		return false;
	}

	// 检查受影响的行数
	int rows_affected = mysql_stmt_affected_rows(stmt);
	mysql_stmt_close(stmt);

	return (rows_affected > 0);
}