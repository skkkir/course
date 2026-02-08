#ifndef SERVER_H
#define SERVER_H

#include "RequestHandler.h"
#include <string>
#include <thread>
#include <vector>
#include <atomic>
#include <mutex>

using namespace std;

class Server {
public:
    Server();
    ~Server();
    
    bool start(const string& host, int port);
    void stop();
    bool isRunning() const;
    
private:
    int serverSocket;
    atomic<bool> running;
    vector<thread> clientThreads;
    mutex threadsMutex;
    RequestHandler requestHandler;
    
    void acceptConnections();
    void handleClient(int clientSocket);
    string receiveData(int socket);
    bool sendData(int socket, const string& data);
};

#endif
