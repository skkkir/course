#include "Config.h"
#include "Database.h"
#include "Server.h"
#include <iostream>
#include <csignal>
#include <fstream>

using namespace std;

Server* serverInstance = nullptr;

void signalHandler(int signal) {
    if (serverInstance != nullptr) {
        cout << "Завершение работы сервера..." << endl;
        serverInstance->stop();
    }
}

bool initDatabase() {
    Database& db = Database::getInstance();
    Config& config = Config::getInstance();
    
    if (!db.connect()) {
        cerr << "Не удалось подключиться к базе данных" << endl;
        return false;
    }
    
    if (!db.loadQueries(config.getSqlPath())) {
        cerr << "Не удалось загрузить SQL-запросы" << endl;
        return false;
    }
    
    return true;
}

int main() {
    Config& config = Config::getInstance();
    
    if (!config.load("/app/.env")) {
        config.load(".env");
    }
    
    if (!initDatabase()) {
        return 1;
    }
    
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    
    Server server;
    serverInstance = &server;
    
    if (!server.start(config.getServerHost(), config.getServerPort())) {
        cerr << "Не удалось запустить сервер" << endl;
        return 1;
    }
    
    return 0;
}
