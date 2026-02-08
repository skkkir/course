#ifndef CONFIG_H
#define CONFIG_H

#include <string>

using namespace std;

class Config {
public:
    static Config& getInstance();
    
    bool load(const string& envFile);
    
    string getDbHost() const;
    string getDbPort() const;
    string getDbName() const;
    string getDbUser() const;
    string getDbPassword() const;
    string getServerHost() const;
    int getServerPort() const;
    string getSqlPath() const;
    int getSessionDurationHours() const;
    int getMinPasswordLength() const;
    int getSaltLength() const;
    
private:
    Config();
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;
    
    string dbHost;
    string dbPort;
    string dbName;
    string dbUser;
    string dbPassword;
    string serverHost;
    int serverPort;
    string sqlPath;
    int sessionDurationHours;
    int minPasswordLength;
    int saltLength;
    
    string trim(const string& str);
    string getEnvValue(const string& key);
    int getEnvInt(const string& key);
};

#endif
