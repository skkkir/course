#include "Protocol.h"
#include <sstream>
#include <algorithm>

using namespace std;

string Protocol::escape(const string& str) {
    string result;
    result.reserve(str.length() * 2);
    
    for (char c : str) {
        if (c == '|') {
            result += "\\p";
        } else if (c == '=') {
            result += "\\e";
        } else if (c == '\n') {
            result += "\\n";
        } else if (c == '\\') {
            result += "\\\\";
        } else if (c == ';') {
            result += "\\s";
        } else {
            result += c;
        }
    }
    
    return result;
}

string Protocol::unescape(const string& str) {
    string result;
    result.reserve(str.length());
    
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] == '\\' && i + 1 < str.length()) {
            char next = str[i + 1];
            if (next == 'p') {
                result += '|';
                i++;
            } else if (next == 'e') {
                result += '=';
                i++;
            } else if (next == 'n') {
                result += '\n';
                i++;
            } else if (next == '\\') {
                result += '\\';
                i++;
            } else if (next == 's') {
                result += ';';
                i++;
            } else {
                result += str[i];
            }
        } else {
            result += str[i];
        }
    }
    
    return result;
}

vector<string> Protocol::split(const string& str, char delimiter) {
    vector<string> parts;
    string current;
    bool escaped = false;
    
    for (size_t i = 0; i < str.length(); i++) {
        if (escaped) {
            current += str[i];
            escaped = false;
        } else if (str[i] == '\\') {
            current += str[i];
            escaped = true;
        } else if (str[i] == delimiter) {
            parts.push_back(current);
            current.clear();
        } else {
            current += str[i];
        }
    }
    
    if (!current.empty()) {
        parts.push_back(current);
    }
    
    return parts;
}

Request Protocol::parseRequest(const string& rawData) {
    Request req;
    
    vector<string> parts = split(rawData, '|');
    
    for (const auto& part : parts) {
        size_t eqPos = part.find('=');
        if (eqPos == string::npos) {
            continue;
        }
        
        string key = part.substr(0, eqPos);
        string value = unescape(part.substr(eqPos + 1));
        
        if (key == "action") {
            req.action = value;
        } else if (key == "session") {
            req.sessionToken = value;
        } else {
            req.data[key] = value;
        }
    }
    
    return req;
}

string Protocol::serializeResponse(const Response& response) {
    stringstream ss;
    
    ss << "success=" << (response.success ? "1" : "0");
    ss << "|message=" << escape(response.message);
    
    for (const auto& pair : response.data) {
        ss << "|" << escape(pair.first) << "=" << escape(pair.second);
    }
    
    if (!response.dataList.empty()) {
        ss << "|list_count=" << response.dataList.size();
        
        for (size_t i = 0; i < response.dataList.size(); i++) {
            for (const auto& pair : response.dataList[i]) {
                ss << "|item_" << i << "_" << escape(pair.first) << "=" << escape(pair.second);
            }
        }
    }
    
    return ss.str();
}

string Protocol::serializeRequest(const Request& request) {
    stringstream ss;
    
    ss << "action=" << escape(request.action);
    
    if (!request.sessionToken.empty()) {
        ss << "|session=" << escape(request.sessionToken);
    }
    
    for (const auto& pair : request.data) {
        ss << "|" << escape(pair.first) << "=" << escape(pair.second);
    }
    
    return ss.str();
}

Response Protocol::parseResponse(const string& rawData) {
    Response resp;
    resp.success = false;
    
    vector<string> parts = split(rawData, '|');
    
    int listCount = 0;
    
    for (const auto& part : parts) {
        size_t eqPos = part.find('=');
        if (eqPos == string::npos) {
            continue;
        }
        
        string key = part.substr(0, eqPos);
        string value = unescape(part.substr(eqPos + 1));
        
        if (key == "success") {
            resp.success = (value == "1");
        } else if (key == "message") {
            resp.message = value;
        } else if (key == "list_count") {
            listCount = stoi(value);
            resp.dataList.resize(listCount);
        } else if (key.substr(0, 5) == "item_") {
            size_t firstUnderscore = key.find('_');
            size_t secondUnderscore = key.find('_', firstUnderscore + 1);
            
            if (secondUnderscore != string::npos) {
                int index = stoi(key.substr(firstUnderscore + 1, secondUnderscore - firstUnderscore - 1));
                string itemKey = key.substr(secondUnderscore + 1);
                
                if (index >= 0 && index < static_cast<int>(resp.dataList.size())) {
                    resp.dataList[index][itemKey] = value;
                }
            }
        } else {
            resp.data[key] = value;
        }
    }
    
    return resp;
}
