#include "Config.h"
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <algorithm>
#include <stdexcept>
#include <iostream>

using namespace std;

Config::Config() 
    : dbHost("")
    , dbPort("")
    , dbName("")
    , dbUser("")
    , dbPassword("")
    , serverHost("")
    , serverPort(0)
    , sqlPath("")
    , sessionDurationHours(0)
    , minPasswordLength(0)
    , saltLength(0) {
}

Config& Config::getInstance() {
    static Config instance;
    return instance;
}

string Config::trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

string Config::getEnvValue(const string& key) {
    const char* val = getenv(key.c_str());
    if (val == nullptr || string(val).empty()) {
        throw runtime_error("Required environment variable not set: " + key);
    }
    return string(val);
}

int Config::getEnvInt(const string& key) {
    string val = getEnvValue(key);
    try {
        return stoi(val);
    } catch (...) {
        throw runtime_error("Invalid integer value for: " + key);
    }
}

bool Config::load(const string& envFile) {
    ifstream file(envFile);
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            line = trim(line);
            if (line.empty() || line[0] == '#') {
                continue;
            }
            
            size_t pos = line.find('=');
            if (pos == string::npos) {
                continue;
            }
            
            string key = trim(line.substr(0, pos));
            string value = trim(line.substr(pos + 1));
            
            if (!value.empty() && value.front() == '"' && value.back() == '"') {
                value = value.substr(1, value.length() - 2);
            }
            
            setenv(key.c_str(), value.c_str(), 0);
        }
        file.close();
    }
    
    try {
        dbHost = getEnvValue("DB_HOST");
        dbPort = getEnvValue("DB_PORT");
        dbName = getEnvValue("DB_NAME");
        dbUser = getEnvValue("DB_USER");
        dbPassword = getEnvValue("DB_PASSWORD");
        serverHost = getEnvValue("SERVER_HOST");
        serverPort = getEnvInt("SERVER_PORT");
        sqlPath = getEnvValue("SQL_PATH");
        sessionDurationHours = getEnvInt("SESSION_DURATION_HOURS");
        minPasswordLength = getEnvInt("MIN_PASSWORD_LENGTH");
        saltLength = getEnvInt("SALT_LENGTH");
    } catch (const exception& e) {
        cerr << "Configuration error: " << e.what() << endl;
        return false;
    }
    
    return true;
}

string Config::getDbHost() const { return dbHost; }
string Config::getDbPort() const { return dbPort; }
string Config::getDbName() const { return dbName; }
string Config::getDbUser() const { return dbUser; }
string Config::getDbPassword() const { return dbPassword; }
string Config::getServerHost() const { return serverHost; }
int Config::getServerPort() const { return serverPort; }
string Config::getSqlPath() const { return sqlPath; }
int Config::getSessionDurationHours() const { return sessionDurationHours; }
int Config::getMinPasswordLength() const { return minPasswordLength; }
int Config::getSaltLength() const { return saltLength; }
