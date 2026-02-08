#include "Application.h"
#include <iostream>
#include <cstdlib>
#include <fstream>
using namespace std;
string getEnvVar(const string& key, const string& defaultValue) {
    const char* val = getenv(key.c_str());
    if (val != nullptr) {
        return string(val);
    }
    return defaultValue;
}
void loadEnvFile(const string& path) {
    ifstream file(path);
    if (!file.is_open()) {
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        size_t pos = line.find('=');
        if (pos == string::npos) {
            continue;
        }
        string key = line.substr(0, pos);
        string value = line.substr(pos + 1);
        size_t start = key.find_first_not_of(" \t");
        size_t end = key.find_last_not_of(" \t");
        if (start != string::npos) {
            key = key.substr(start, end - start + 1);
        }
        start = value.find_first_not_of(" \t\r\n");
        end = value.find_last_not_of(" \t\r\n");
        if (start != string::npos) {
            value = value.substr(start, end - start + 1);
        }
        if (!value.empty() && value.front() == '"' && value.back() == '"') {
            value = value.substr(1, value.length() - 2);
        }
        setenv(key.c_str(), value.c_str(), 0);
    }
    file.close();
}
int main() {
    loadEnvFile(".env");
    loadEnvFile("/app/.env");
    string serverHost = getEnvVar("SERVER_HOST", "127.0.0.1");
    int serverPort = stoi(getEnvVar("SERVER_PORT", "8080"));
    Application app;
    return app.run(serverHost, serverPort);
}
