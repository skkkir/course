#ifndef REGISTER_SCREEN_H
#define REGISTER_SCREEN_H
#include "Screen.h"
#include "UIComponents.h"
using namespace std;
class RegisterScreen : public Screen {
public:
    RegisterScreen();
    void init(sf::Font& font, NetworkClient& client) override;
    void handleEvent(sf::Event& event, sf::RenderWindow& window) override;
    void update(sf::RenderWindow& window) override;
    void draw(sf::RenderWindow& window) override;
    ScreenType getNextScreen() const override;
    bool shouldChangeScreen() const override;
    void resetScreenChange() override;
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
    Label confirmLabel;
    TextInput confirmInput;
    Label hintLabel;
    Button registerButton;
    Button backButton;
    Label messageLabel;
    sf::RectangleShape messageBg;
    sf::RectangleShape decorLine;
    ScreenType nextScreen;
    bool changeScreen;
    float animationTime;
};
#endif
