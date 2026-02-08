#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <string>
#include <map>
#include <vector>

using namespace std;

struct Request {
    string action;
    string sessionToken;
    map<string, string> data;
};

struct Response {
    bool success;
    string message;
    map<string, string> data;
    vector<map<string, string>> dataList;
};

class Protocol {
public:
    static Request parseRequest(const string& rawData);
    static string serializeResponse(const Response& response);
    static string serializeRequest(const Request& request);
    static Response parseResponse(const string& rawData);
    
private:
    static string escape(const string& str);
    static string unescape(const string& str);
    static vector<string> split(const string& str, char delimiter);
};

#endif
