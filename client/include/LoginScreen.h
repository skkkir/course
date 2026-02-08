#ifndef LOGIN_SCREEN_H
#define LOGIN_SCREEN_H
#include "Screen.h"
#include "UIComponents.h"
using namespace std;
class LoginScreen : public Screen {
public:
    LoginScreen();
    void init(sf::Font& font, NetworkClient& client) override;
    void handleEvent(sf::Event& event, sf::RenderWindow& window) override;
    void update(sf::RenderWindow& window) override;
    void draw(sf::RenderWindow& window) override;
    ScreenType getNextScreen() const override;
    bool shouldChangeScreen() const override;
    void resetScreenChange() override;
    string getUserName() const { return userName; }
private:
    sf::Font* fontPtr;
    NetworkClient* clientPtr;
    Panel panel;
    Label titleLabel;
    Label subtitleLabel;
    Label lastNameLabel;
    TextInput lastNameInput;
    Label firstNameLabel;
    TextInput firstNameInput;
    Label middleNameLabel;
    TextInput middleNameInput;
    Label passwordLabel;
    TextInput passwordInput;
    Button loginButton;
    Button registerButton;
    Label messageLabel;
    sf::RectangleShape messageBg;
    sf::RectangleShape decorLine;
    sf::CircleShape decorCircle1;
    sf::CircleShape decorCircle2;
    ScreenType nextScreen;
    bool changeScreen;
    string userName;
    float animationTime;
};
#endif
