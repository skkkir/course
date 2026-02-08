#ifndef APPLICATION_H
#define APPLICATION_H
#include <SFML/Graphics.hpp>
#include <memory>
#include "NetworkClient.h"
#include "Screen.h"
#include "LoginScreen.h"
#include "RegisterScreen.h"
#include "MainScreen.h"
#include "TasksScreen.h"
#include "MeetingsScreen.h"
#include "NotesScreen.h"
#include "ReportsScreen.h"
using namespace std;
class Application {
public:
    Application();
    int run(const string& serverHost, int serverPort);
private:
    void changeScreen(ScreenType type);
    sf::RenderWindow window;
    sf::Font font;
    NetworkClient client;
    unique_ptr<LoginScreen> loginScreen;
    unique_ptr<RegisterScreen> registerScreen;
    unique_ptr<MainScreen> mainScreen;
    unique_ptr<TasksScreen> tasksScreen;
    unique_ptr<MeetingsScreen> meetingsScreen;
    unique_ptr<NotesScreen> notesScreen;
    unique_ptr<ReportsScreen> reportsScreen;
    Screen* currentScreen;
    ScreenType currentScreenType;
};
#endif
