#include "RegisterScreen.h"
#include "UIColors.h"
#include <cmath>
using namespace std;
RegisterScreen::RegisterScreen() : fontPtr(nullptr), clientPtr(nullptr), nextScreen(ScreenType::Register), changeScreen(false), animationTime(0) {
}
void RegisterScreen::init(sf::Font& font, NetworkClient& client) {
    fontPtr = &font;
    clientPtr = &client;
    float centerX = 400;
    float panelWidth = 460;
    float panelHeight = 560;
    float panelX = centerX - panelWidth / 2;
    float panelY = 20;
    panel.create(panelX, panelY, panelWidth, panelHeight);
    decorLine.setSize(sf::Vector2f(panelWidth - 60, 3));
    decorLine.setPosition(panelX + 30, panelY + 75);
    decorLine.setFillColor(Colors::accent);
    titleLabel.create(0, panelY + 22, "Регистрация", font, 26);
    sf::FloatRect titleBounds = titleLabel.getBounds();
    titleLabel.setPosition(centerX - titleBounds.width / 2, panelY + 22);
    titleLabel.setColor(Colors::darkBrown);
    subtitleLabel.create(0, panelY + 52, "Создайте новый аккаунт", font, 12);
    sf::FloatRect subBounds = subtitleLabel.getBounds();
    subtitleLabel.setPosition(centerX - subBounds.width / 2, panelY + 52);
    subtitleLabel.setColor(sf::Color(120, 100, 80));
    float inputY = panelY + 95;
    float inputHeight = 38;
    float labelGap = 20;
    float inputGap = 46;
    lastNameLabel.create(panelX + 30, inputY, "Фамилия: *", font, 13);
    lastNameLabel.setColor(Colors::darkBrown);
    lastNameInput.create(panelX + 30, inputY + labelGap, panelWidth - 60, inputHeight, "Иванов", font);
    inputY += inputGap + labelGap;
    firstNameLabel.create(panelX + 30, inputY, "Имя: *", font, 13);
    firstNameLabel.setColor(Colors::darkBrown);
    firstNameInput.create(panelX + 30, inputY + labelGap, panelWidth - 60, inputHeight, "Иван", font);
    inputY += inputGap + labelGap;
    middleNameLabel.create(panelX + 30, inputY, "Отчество:", font, 13);
    middleNameLabel.setColor(Colors::darkBrown);
    middleNameInput.create(panelX + 30, inputY + labelGap, panelWidth - 60, inputHeight, "Иванович (необязательно)", font);
    inputY += inputGap + labelGap;
    passwordLabel.create(panelX + 30, inputY, "Пароль: *", font, 13);
    passwordLabel.setColor(Colors::darkBrown);
    passwordInput.create(panelX + 30, inputY + labelGap, panelWidth - 60, inputHeight, "Минимум 6 символов", font, true);
    inputY += inputGap + labelGap;
    confirmLabel.create(panelX + 30, inputY, "Подтвердите пароль: *", font, 13);
    confirmLabel.setColor(Colors::darkBrown);
    confirmInput.create(panelX + 30, inputY + labelGap, panelWidth - 60, inputHeight, "Повторите пароль", font, true);
    hintLabel.create(panelX + 30, inputY + labelGap + inputHeight + 8, "* - обязательные поля", font, 11);
    hintLabel.setColor(sf::Color(140, 120, 100));
    inputY += inputGap + labelGap + 25;
    registerButton.create(panelX + 30, inputY, panelWidth - 60, 48, "Зарегистрироваться", font);
    backButton.create(panelX + 30, inputY + 56, panelWidth - 60, 36, "Уже есть аккаунт? Войти", font);
    
    messageLabel.create(panelX + 30, panelY + panelHeight - 32, "", font, 12);
}
void RegisterScreen::handleEvent(sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        lastNameInput.setFocused(false);
        firstNameInput.setFocused(false);
        middleNameInput.setFocused(false);
        passwordInput.setFocused(false);
        confirmInput.setFocused(false);
        if (lastNameInput.containsPoint(mousePos)) {
            lastNameInput.setFocused(true);
        } else if (firstNameInput.containsPoint(mousePos)) {
            firstNameInput.setFocused(true);
        } else if (middleNameInput.containsPoint(mousePos)) {
            middleNameInput.setFocused(true);
        } else if (passwordInput.containsPoint(mousePos)) {
            passwordInput.setFocused(true);
        } else if (confirmInput.containsPoint(mousePos)) {
            confirmInput.setFocused(true);
        }
    }
    if (event.type == sf::Event::TextEntered) {
        lastNameInput.handleEvent(event);
        firstNameInput.handleEvent(event);
        middleNameInput.handleEvent(event);
        passwordInput.handleEvent(event);
        confirmInput.handleEvent(event);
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
        } else if (passwordInput.isFocused()) {
            passwordInput.setFocused(false);
            confirmInput.setFocused(true);
        } else {
            confirmInput.setFocused(false);
            lastNameInput.setFocused(true);
        }
    }
}
void RegisterScreen::update(sf::RenderWindow& window) {
    animationTime += 0.016f;
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    if (registerButton.isClicked(mousePos, mousePressed)) {
        string lastName = lastNameInput.getText();
        string firstName = firstNameInput.getText();
        string middleName = middleNameInput.getText();
        string password = passwordInput.getText();
        string confirm = confirmInput.getText();
        string fullName = lastName + " " + firstName;
        if (!middleName.empty()) {
            fullName += " " + middleName;
        }
        ClientRequest req;
        req.action = "register";
        req.data["full_name"] = fullName;
        req.data["password"] = password;
        ClientResponse resp = clientPtr->sendRequest(req);
        if (resp.success) {
            messageLabel.setText("Регистрация успешна! Войдите в систему.");
            messageLabel.setColor(Colors::success);
            nextScreen = ScreenType::Login;
            changeScreen = true;
        } else {
            messageLabel.setText(resp.message);
            messageLabel.setColor(Colors::error);
        }
    }
    if (backButton.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Login;
        changeScreen = true;
    }
}
void RegisterScreen::draw(sf::RenderWindow& window) {
    float pulse = (sin(animationTime * 2) + 1) * 0.5f;
    sf::Color accentPulse(
        static_cast<sf::Uint8>(Colors::accent.r + pulse * 20),
        static_cast<sf::Uint8>(Colors::accent.g + pulse * 10),
        static_cast<sf::Uint8>(Colors::accent.b)
    );
    decorLine.setFillColor(accentPulse);
    panel.draw(window);
    window.draw(decorLine);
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
    confirmLabel.draw(window);
    confirmInput.draw(window);
    hintLabel.draw(window);
    registerButton.draw(window);
    backButton.draw(window);
    messageLabel.draw(window);
}
ScreenType RegisterScreen::getNextScreen() const {
    return nextScreen;
}
bool RegisterScreen::shouldChangeScreen() const {
    return changeScreen;
}
void RegisterScreen::resetScreenChange() {
    changeScreen = false;
    lastNameInput.clear();
    firstNameInput.clear();
    middleNameInput.clear();
    passwordInput.clear();
    confirmInput.clear();
    messageLabel.setText("");
}
