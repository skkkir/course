#include "LoginScreen.h"
#include "UIColors.h"
#include <cmath>
using namespace std;
LoginScreen::LoginScreen() : fontPtr(nullptr), clientPtr(nullptr), nextScreen(ScreenType::Login), changeScreen(false), animationTime(0) {
}
void LoginScreen::init(sf::Font& font, NetworkClient& client) {
    fontPtr = &font;
    clientPtr = &client;
    float centerX = 400;
    float panelWidth = 440;
    float panelHeight = 520;
    float panelX = centerX - panelWidth / 2;
    float panelY = 40;
    panel.create(panelX, panelY, panelWidth, panelHeight);
    decorLine.setSize(sf::Vector2f(panelWidth - 60, 3));
    decorLine.setPosition(panelX + 30, panelY + 85);
    decorLine.setFillColor(Colors::accent);
    decorCircle1.setRadius(8);
    decorCircle1.setPosition(panelX + 30, panelY + 78);
    decorCircle1.setFillColor(Colors::accent);
    decorCircle2.setRadius(8);
    decorCircle2.setPosition(panelX + panelWidth - 46, panelY + 78);
    decorCircle2.setFillColor(Colors::accent);
    titleLabel.create(0, panelY + 25, "Тайм-менеджмент ИБ", font, 26);
    sf::FloatRect titleBounds = titleLabel.getBounds();
    titleLabel.setPosition(centerX - titleBounds.width / 2, panelY + 25);
    titleLabel.setColor(Colors::darkBrown);
    subtitleLabel.create(0, panelY + 55, "Система управления временем", font, 12);
    sf::FloatRect subBounds = subtitleLabel.getBounds();
    subtitleLabel.setPosition(centerX - subBounds.width / 2, panelY + 55);
    subtitleLabel.setColor(sf::Color(120, 100, 80));
    float inputY = panelY + 105;
    float inputHeight = 40;
    float labelGap = 22;
    float inputGap = 50;
    lastNameLabel.create(panelX + 30, inputY, "Фамилия:", font, 14);
    lastNameLabel.setColor(Colors::darkBrown);
    lastNameInput.create(panelX + 30, inputY + labelGap, panelWidth - 60, inputHeight, "Иванов", font);
    inputY += inputGap + labelGap;
    firstNameLabel.create(panelX + 30, inputY, "Имя:", font, 14);
    firstNameLabel.setColor(Colors::darkBrown);
    firstNameInput.create(panelX + 30, inputY + labelGap, panelWidth - 60, inputHeight, "Иван", font);
    inputY += inputGap + labelGap;
    middleNameLabel.create(panelX + 30, inputY, "Отчество:", font, 14);
    middleNameLabel.setColor(Colors::darkBrown);
    middleNameInput.create(panelX + 30, inputY + labelGap, panelWidth - 60, inputHeight, "Иванович", font);
    inputY += inputGap + labelGap;
    passwordLabel.create(panelX + 30, inputY, "Пароль:", font, 14);
    passwordLabel.setColor(Colors::darkBrown);
    passwordInput.create(panelX + 30, inputY + labelGap, panelWidth - 60, inputHeight, "Введите пароль", font, true);
    inputY += inputGap + labelGap + 15;
    loginButton.create(panelX + 30, inputY, panelWidth - 60, 48, "Войти в систему", font);
    registerButton.create(panelX + 30, inputY + 58, panelWidth - 60, 38, "Создать аккаунт", font);
    
    messageLabel.create(panelX + 30, panelY + panelHeight - 35, "", font, 12);
}
void LoginScreen::handleEvent(sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        lastNameInput.setFocused(false);
        firstNameInput.setFocused(false);
        middleNameInput.setFocused(false);
        passwordInput.setFocused(false);
        if (lastNameInput.containsPoint(mousePos)) {
            lastNameInput.setFocused(true);
        } else if (firstNameInput.containsPoint(mousePos)) {
            firstNameInput.setFocused(true);
        } else if (middleNameInput.containsPoint(mousePos)) {
            middleNameInput.setFocused(true);
        } else if (passwordInput.containsPoint(mousePos)) {
            passwordInput.setFocused(true);
        }
    }
    if (event.type == sf::Event::TextEntered) {
        lastNameInput.handleEvent(event);
        firstNameInput.handleEvent(event);
        middleNameInput.handleEvent(event);
        passwordInput.handleEvent(event);
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Tab) {
        if (lastNameInput.isFocused()) {
            lastNameInput.setFocused(false);
            firstNameInput.setFocused(true);
        } else if (firstNameInput.isFocused()) {
            firstNameInput.setFocused(false);
            middleNameInput.setFocused(true);
        } else if (middleNameInput.isFocused()) {
            middleNameInput.setFocused(false);
            passwordInput.setFocused(true);
        } else {
            passwordInput.setFocused(false);
            lastNameInput.setFocused(true);
        }
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Return) {
        string lastName = lastNameInput.getText();
        string firstName = firstNameInput.getText();
        string middleName = middleNameInput.getText();
        string password = passwordInput.getText();
        if (!lastName.empty() && !firstName.empty() && !password.empty()) {
            string fullName = lastName + " " + firstName;
            if (!middleName.empty()) {
                fullName += " " + middleName;
            }
            ClientRequest req;
            req.action = "login";
            req.data["full_name"] = fullName;
            req.data["password"] = password;
            ClientResponse resp = clientPtr->sendRequest(req);
            if (resp.success) {
                clientPtr->setSessionToken(resp.data["session_token"]);
                userName = resp.data["user_name"];
                messageLabel.setText("");
                nextScreen = ScreenType::Main;
                changeScreen = true;
            } else {
                messageLabel.setText(resp.message);
                messageLabel.setColor(Colors::error);
            }
        }
    }
}
void LoginScreen::update(sf::RenderWindow& window) {
    animationTime += 0.016f;
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    if (loginButton.isClicked(mousePos, mousePressed)) {
        string lastName = lastNameInput.getText();
        string firstName = firstNameInput.getText();
        string middleName = middleNameInput.getText();
        string password = passwordInput.getText();
        if (lastName.empty() || firstName.empty() || password.empty()) {
            messageLabel.setText("Заполните обязательные поля");
            messageLabel.setColor(Colors::error);
            return;
        }
        string fullName = lastName + " " + firstName;
        if (!middleName.empty()) {
            fullName += " " + middleName;
        }
        ClientRequest req;
        req.action = "login";
        req.data["full_name"] = fullName;
        req.data["password"] = password;
        ClientResponse resp = clientPtr->sendRequest(req);
        if (resp.success) {
            clientPtr->setSessionToken(resp.data["session_token"]);
            userName = resp.data["user_name"];
            messageLabel.setText("");
            nextScreen = ScreenType::Main;
            changeScreen = true;
        } else {
            messageLabel.setText(resp.message);
            messageLabel.setColor(Colors::error);
        }
    }
    if (registerButton.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Register;
        changeScreen = true;
    }
}
void LoginScreen::draw(sf::RenderWindow& window) {
    float pulse = (sin(animationTime * 2) + 1) * 0.5f;
    sf::Color accentPulse(
        static_cast<sf::Uint8>(Colors::accent.r + pulse * 20),
        static_cast<sf::Uint8>(Colors::accent.g + pulse * 10),
        static_cast<sf::Uint8>(Colors::accent.b)
    );
    decorLine.setFillColor(accentPulse);
    decorCircle1.setFillColor(accentPulse);
    decorCircle2.setFillColor(accentPulse);
    panel.draw(window);
    window.draw(decorLine);
    window.draw(decorCircle1);
    window.draw(decorCircle2);
    titleLabel.draw(window);
    subtitleLabel.draw(window);
    lastNameLabel.draw(window);
    lastNameInput.draw(window);
    firstNameLabel.draw(window);
    firstNameInput.draw(window);
    middleNameLabel.draw(window);
    middleNameInput.draw(window);
    passwordLabel.draw(window);
    passwordInput.draw(window);
    loginButton.draw(window);
    registerButton.draw(window);
    messageLabel.draw(window);
}
ScreenType LoginScreen::getNextScreen() const {
    return nextScreen;
}
bool LoginScreen::shouldChangeScreen() const {
    return changeScreen;
}
void LoginScreen::resetScreenChange() {
    changeScreen = false;
    lastNameInput.clear();
    firstNameInput.clear();
    middleNameInput.clear();
    passwordInput.clear();
    messageLabel.setText("");
}
