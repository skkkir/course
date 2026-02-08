#ifndef SCREEN_H
#define SCREEN_H
#include <SFML/Graphics.hpp>
#include "NetworkClient.h"
using namespace std;
enum class ScreenType {
    Login,
    Register,
    Main,
    Tasks,
    Meetings,
    Notes,
    Reports
};
class Screen {
public:
    virtual ~Screen() = default;
    virtual void init(sf::Font& font, NetworkClient& client) = 0;
    virtual void handleEvent(sf::Event& event, sf::RenderWindow& window) = 0;
    virtual void update(sf::RenderWindow& window) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual ScreenType getNextScreen() const = 0;
    virtual bool shouldChangeScreen() const = 0;
    virtual void resetScreenChange() = 0;
};
#endif
