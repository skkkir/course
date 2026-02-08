#include "Database.h"
#include "Config.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

Database::Database() : connection(nullptr) {
}

Database::~Database() {
    disconnect();
}

Database& Database::getInstance() {
    static Database instance;
    return instance;
}

bool Database::connect() {
    lock_guard<mutex> lock(dbMutex);
    
    if (connection != nullptr) {
        return true;
    }
    
    Config& config = Config::getInstance();
    
    string connStr = "host=" + config.getDbHost() +
                     " port=" + config.getDbPort() +
                     " dbname=" + config.getDbName() +
                     " user=" + config.getDbUser() +
                     " password=" + config.getDbPassword();
    
    connection = PQconnectdb(connStr.c_str());
    
    if (PQstatus(connection) != CONNECTION_OK) {
        cerr << "Ошибка подключения к базе данных: " << PQerrorMessage(connection) << endl;
        PQfinish(connection);
        connection = nullptr;
        return false;
    }
    
    return true;
}

void Database::disconnect() {
    lock_guard<mutex> lock(dbMutex);
    
    if (connection != nullptr) {
        PQfinish(connection);
        connection = nullptr;
    }
}

bool Database::isConnected() const {
    lock_guard<mutex> lock(dbMutex);
    return connection != nullptr && PQstatus(connection) == CONNECTION_OK;
}

bool Database::loadQueries(const string& filePath) {
    lock_guard<mutex> lock(dbMutex);
    
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Не удалось открыть SQL-файл: " << filePath << endl;
        return false;
    }
    
    string line;
    string currentName;
    string currentQuery;
    
    while (getline(file, line)) {
        if (line.substr(0, 8) == "-- name:") {
            if (!currentName.empty() && !currentQuery.empty()) {
                queries[currentName] = currentQuery;
            }
            currentName = line.substr(9);
            size_t start = currentName.find_first_not_of(" \t");
            size_t end = currentName.find_last_not_of(" \t\r\n");
            if (start != string::npos && end != string::npos) {
                currentName = currentName.substr(start, end - start + 1);
            }
            currentQuery.clear();
        } else if (!currentName.empty()) {
            if (!currentQuery.empty()) {
                currentQuery += "\n";
            }
            currentQuery += line;
        }
    }
    
    if (!currentName.empty() && !currentQuery.empty()) {
        queries[currentName] = currentQuery;
    }
    
    file.close();
    return true;
}

string Database::getQuery(const string& name) const {
    auto it = queries.find(name);
    if (it != queries.end()) {
        return it->second;
    }
    return "";
}

string Database::escapeString(const string& str) const {
    if (connection == nullptr) {
        return str;
    }
    
    char* escaped = PQescapeLiteral(connection, str.c_str(), str.length());
    if (escaped == nullptr) {
        return str;
    }
    
    string result(escaped);
    PQfreemem(escaped);
    return result;
}

vector<map<string, string>> Database::executeQuery(const string& queryName, const vector<string>& params) {
    lock_guard<mutex> lock(dbMutex);
    
    vector<map<string, string>> results;
    
    if (connection == nullptr) {
        return results;
    }
    
    string query = getQuery(queryName);
    if (query.empty()) {
        cerr << "Запрос не найден: " << queryName << endl;
        return results;
    }
    
    vector<const char*> paramValues;
    for (const auto& param : params) {
        paramValues.push_back(param.c_str());
    }
    
    PGresult* res = PQexecParams(connection, query.c_str(), 
                                  static_cast<int>(params.size()),
                                  nullptr, 
                                  paramValues.data(),
                                  nullptr, nullptr, 0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        cerr << "Ошибка выполнения запроса: " << PQerrorMessage(connection) << endl;
        PQclear(res);
        return results;
    }
    
    int numRows = PQntuples(res);
    int numCols = PQnfields(res);
    
    for (int i = 0; i < numRows; i++) {
        map<string, string> row;
        for (int j = 0; j < numCols; j++) {
            string colName = PQfname(res, j);
            string value = PQgetisnull(res, i, j) ? "" : PQgetvalue(res, i, j);
            row[colName] = value;
        }
        results.push_back(row);
    }
    
    PQclear(res);
    return results;
}

bool Database::executeNonQuery(const string& queryName, const vector<string>& params) {
    lock_guard<mutex> lock(dbMutex);
    
    if (connection == nullptr) {
        return false;
    }
    
    string query = getQuery(queryName);
    if (query.empty()) {
        cerr << "Запрос не найден: " << queryName << endl;
        return false;
    }
    
    vector<const char*> paramValues;
    for (const auto& param : params) {
        paramValues.push_back(param.c_str());
    }
    
    PGresult* res = PQexecParams(connection, query.c_str(),
                                  static_cast<int>(params.size()),
                                  nullptr,
                                  paramValues.data(),
                                  nullptr, nullptr, 0);
    
    ExecStatusType status = PQresultStatus(res);
    bool success = (status == PGRES_COMMAND_OK || status == PGRES_TUPLES_OK);
    
    if (!success) {
        cerr << "Ошибка выполнения запроса: " << PQerrorMessage(connection) << endl;
    }
    
    PQclear(res);
    return success;
}

string Database::executeScalar(const string& queryName, const vector<string>& params) {
    auto results = executeQuery(queryName, params);
    
    if (results.empty() || results[0].empty()) {
        return "";
    }
    
    return results[0].begin()->second;
}

map<string, string> Database::executeSingleRow(const string& queryName, const vector<string>& params) {
    auto results = executeQuery(queryName, params);
    
    if (results.empty()) {
        return map<string, string>();
    }
    
    return results[0];
}
