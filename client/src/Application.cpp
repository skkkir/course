#include "Application.h"
#include "UIColors.h"
#include <iostream>
using namespace std;
Application::Application() : currentScreen(nullptr), currentScreenType(ScreenType::Login) {
}
int Application::run(const string& serverHost, int serverPort) {
    if (!client.connect(serverHost, serverPort)) {
        cerr << "Failed to connect to server at " << serverHost << ":" << serverPort << endl;
        return 1;
    }
    window.create(sf::VideoMode(800, 600), "Time Manager - ISB", sf::Style::Close);
    window.setFramerateLimit(60);
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        if (!font.loadFromFile("/usr/share/fonts/TTF/DejaVuSans.ttf")) {
            if (!font.loadFromFile("DejaVuSans.ttf")) {
                cerr << "Failed to load font" << endl;
                return 1;
            }
        }
    }
    loginScreen = make_unique<LoginScreen>();
    registerScreen = make_unique<RegisterScreen>();
    mainScreen = make_unique<MainScreen>();
    tasksScreen = make_unique<TasksScreen>();
    meetingsScreen = make_unique<MeetingsScreen>();
    notesScreen = make_unique<NotesScreen>();
    reportsScreen = make_unique<ReportsScreen>();
    loginScreen->init(font, client);
    registerScreen->init(font, client);
    mainScreen->init(font, client);
    tasksScreen->init(font, client);
    meetingsScreen->init(font, client);
    notesScreen->init(font, client);
    reportsScreen->init(font, client);
    currentScreen = loginScreen.get();
    currentScreenType = ScreenType::Login;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (currentScreen) {
                currentScreen->handleEvent(event, window);
            }
        }
        if (currentScreen) {
            currentScreen->update(window);
            if (currentScreen->shouldChangeScreen()) {
                changeScreen(currentScreen->getNextScreen());
            }
        }
        window.clear(Colors::background);
        if (currentScreen) {
            currentScreen->draw(window);
        }
        window.display();
    }
    client.disconnect();
    return 0;
}
void Application::changeScreen(ScreenType type) {
    if (currentScreen) {
        currentScreen->resetScreenChange();
    }
    currentScreenType = type;
    switch (type) {
        case ScreenType::Login:
            currentScreen = loginScreen.get();
            break;
        case ScreenType::Register:
            currentScreen = registerScreen.get();
            break;
        case ScreenType::Main:
            mainScreen->setUserName(loginScreen->getUserName());
            currentScreen = mainScreen.get();
            break;
        case ScreenType::Tasks:
            currentScreen = tasksScreen.get();
            tasksScreen->resetScreenChange();
            break;
        case ScreenType::Meetings:
            currentScreen = meetingsScreen.get();
            meetingsScreen->resetScreenChange();
            break;
        case ScreenType::Notes:
            currentScreen = notesScreen.get();
            notesScreen->resetScreenChange();
            break;
        case ScreenType::Reports:
            currentScreen = reportsScreen.get();
            reportsScreen->resetScreenChange();
            break;
    }
}
