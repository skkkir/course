#include "NetworkClient.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <sstream>
using namespace std;
NetworkClient::NetworkClient() : socketFd(-1) {
}
NetworkClient::~NetworkClient() {
    disconnect();
}
bool NetworkClient::connect(const string& host, int port) {
    socketFd = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFd < 0) {
        return false;
    }
    struct timeval timeout;
    timeout.tv_sec = 30;
    timeout.tv_usec = 0;
    setsockopt(socketFd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(socketFd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    if (inet_pton(AF_INET, host.c_str(), &serverAddr.sin_addr) <= 0) {
        close(socketFd);
        socketFd = -1;
        return false;
    }
    if (::connect(socketFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        close(socketFd);
        socketFd = -1;
        return false;
    }
    return true;
}
void NetworkClient::disconnect() {
    if (socketFd >= 0) {
        close(socketFd);
        socketFd = -1;
    }
    sessionToken.clear();
}
bool NetworkClient::isConnected() const {
    return socketFd >= 0;
}
void NetworkClient::setSessionToken(const string& token) {
    sessionToken = token;
}
string NetworkClient::getSessionToken() const {
    return sessionToken;
}
string NetworkClient::escape(const string& str) {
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
string NetworkClient::unescape(const string& str) {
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
vector<string> NetworkClient::split(const string& str, char delimiter) {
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
string NetworkClient::serializeRequest(const ClientRequest& request) {
    stringstream ss;
    ss << "action=" << escape(request.action);
    if (!request.sessionToken.empty()) {
        ss << "|session=" << escape(request.sessionToken);
    } else if (!sessionToken.empty()) {
        ss << "|session=" << escape(sessionToken);
    }
    for (const auto& pair : request.data) {
        ss << "|" << escape(pair.first) << "=" << escape(pair.second);
    }
    return ss.str();
}
ClientResponse NetworkClient::parseResponse(const string& data) {
    ClientResponse resp;
    resp.success = false;
    vector<string> parts = split(data, '|');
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
string NetworkClient::sendRaw(const string& data) {
    if (socketFd < 0) {
        return "";
    }
    uint32_t dataLength = htonl(static_cast<uint32_t>(data.length()));
    ssize_t sent = send(socketFd, &dataLength, sizeof(dataLength), 0);
    if (sent <= 0) {
        return "";
    }
    sent = send(socketFd, data.c_str(), data.length(), 0);
    if (sent <= 0) {
        return "";
    }
    uint32_t responseLength = 0;
    ssize_t received = recv(socketFd, &responseLength, sizeof(responseLength), MSG_WAITALL);
    if (received <= 0) {
        return "";
    }
    responseLength = ntohl(responseLength);
    if (responseLength > 1024 * 1024) {
        return "";
    }
    string buffer(responseLength, '\0');
    received = recv(socketFd, &buffer[0], responseLength, MSG_WAITALL);
    if (received <= 0) {
        return "";
    }
    return buffer;
}
ClientResponse NetworkClient::sendRequest(const ClientRequest& request) {
    ClientResponse response;
    response.success = false;
    if (!isConnected()) {
        response.message = "Нет подключения к серверу.";
        return response;
    }
    string serialized = serializeRequest(request);
    string rawResponse = sendRaw(serialized);
    if (rawResponse.empty()) {
        response.message = "Ошибка связи с сервером.";
        return response;
    }
    return parseResponse(rawResponse);
}
