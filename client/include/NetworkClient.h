#ifndef NETWORK_CLIENT_H
#define NETWORK_CLIENT_H
#include <string>
#include <map>
#include <vector>
using namespace std;
struct ClientRequest {
    string action;
    string sessionToken;
    map<string, string> data;
};
struct ClientResponse {
    bool success;
    string message;
    map<string, string> data;
    vector<map<string, string>> dataList;
};
class NetworkClient {
public:
    NetworkClient();
    ~NetworkClient();
    bool connect(const string& host, int port);
    void disconnect();
    bool isConnected() const;
    ClientResponse sendRequest(const ClientRequest& request);
    void setSessionToken(const string& token);
    string getSessionToken() const;
private:
    int socketFd;
    string sessionToken;
    string serializeRequest(const ClientRequest& request);
    ClientResponse parseResponse(const string& data);
    string sendRaw(const string& data);
    string escape(const string& str);
    string unescape(const string& str);
    vector<string> split(const string& str, char delimiter);
};
#endif
