#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <mutex>
#include <libpq-fe.h>

using namespace std;

class Database {
public:
    static Database& getInstance();
    
    bool connect();
    void disconnect();
    bool isConnected() const;
    
    bool loadQueries(const string& filePath);
    string getQuery(const string& name) const;
    
    vector<map<string, string>> executeQuery(const string& queryName, const vector<string>& params);
    bool executeNonQuery(const string& queryName, const vector<string>& params);
    string executeScalar(const string& queryName, const vector<string>& params);
    map<string, string> executeSingleRow(const string& queryName, const vector<string>& params);
    
private:
    Database();
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;
    
    PGconn* connection;
    map<string, string> queries;
    mutable mutex dbMutex;
    
    string escapeString(const string& str) const;
};

#endif
