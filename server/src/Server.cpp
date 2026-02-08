#include "Server.h"
#include "Protocol.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <algorithm>

using namespace std;

Server::Server() : serverSocket(-1), running(false) {
}

Server::~Server() {
    stop();
}

bool Server::start(const string& host, int port) {
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        cerr << "Ошибка создания сокета" << endl;
        return false;
    }
    
    int opt = 1;
    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        cerr << "Не удалось установить параметры сокета" << endl;
        close(serverSocket);
        return false;
    }
    
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    
    if (host == "0.0.0.0") {
        serverAddr.sin_addr.s_addr = INADDR_ANY;
    } else {
        inet_pton(AF_INET, host.c_str(), &serverAddr.sin_addr);
    }
    
    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        cerr << "Не удалось привязать сокет" << endl;
        close(serverSocket);
        return false;
    }
    
    if (listen(serverSocket, 10) < 0) {
        cerr << "Не удалось начать прослушивание сокета" << endl;
        close(serverSocket);
        return false;
    }
    
    running = true;
    
    cout << "Сервер запущен на " << host << ":" << port << endl;
    
    acceptConnections();
    
    return true;
}

void Server::stop() {
    running = false;
    
    if (serverSocket >= 0) {
        shutdown(serverSocket, SHUT_RDWR);
        close(serverSocket);
        serverSocket = -1;
    }
    
    lock_guard<mutex> lock(threadsMutex);
    for (auto& t : clientThreads) {
        if (t.joinable()) {
            t.detach();
        }
    }
    clientThreads.clear();
}

bool Server::isRunning() const {
    return running;
}

void Server::acceptConnections() {
    while (running) {
        struct sockaddr_in clientAddr;
        socklen_t clientLen = sizeof(clientAddr);
        
        int clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientLen);
        
        if (clientSocket < 0) {
            if (running) {
                cerr << "Не удалось принять соединение" << endl;
            }
            continue;
        }
        
        char clientIp[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, INET_ADDRSTRLEN);
        cout << "Клиент подключился с " << clientIp << endl;
        
        lock_guard<mutex> lock(threadsMutex);
        clientThreads.emplace_back(&Server::handleClient, this, clientSocket);
    }
}

void Server::handleClient(int clientSocket) {
    struct timeval timeout;
    timeout.tv_sec = 300;
    timeout.tv_usec = 0;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(clientSocket, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    
    while (running) {
        string data = receiveData(clientSocket);
        
        if (data.empty()) {
            break;
        }
        
        Request request = Protocol::parseRequest(data);
        Response response = requestHandler.handleRequest(request);
        string responseStr = Protocol::serializeResponse(response);
        
        if (!sendData(clientSocket, responseStr)) {
            break;
        }
    }
    
    close(clientSocket);
    cout << "Клиент отключился" << endl;
}

string Server::receiveData(int socket) {
    uint32_t dataLength = 0;
    ssize_t received = recv(socket, &dataLength, sizeof(dataLength), MSG_WAITALL);
    
    if (received <= 0) {
        return "";
    }
    
    dataLength = ntohl(dataLength);
    
    if (dataLength > 1024 * 1024) {
        return "";
    }
    
    string buffer(dataLength, '\0');
    received = recv(socket, &buffer[0], dataLength, MSG_WAITALL);
    
    if (received <= 0) {
        return "";
    }
    
    return buffer;
}

bool Server::sendData(int socket, const string& data) {
    uint32_t dataLength = htonl(static_cast<uint32_t>(data.length()));
    
    ssize_t sent = send(socket, &dataLength, sizeof(dataLength), 0);
    if (sent <= 0) {
        return false;
    }
    
    sent = send(socket, data.c_str(), data.length(), 0);
    return sent > 0;
}
