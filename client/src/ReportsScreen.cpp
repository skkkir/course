#include "ReportsScreen.h"
#include "UIColors.h"
using namespace std;
ReportsScreen::ReportsScreen() : fontPtr(nullptr), clientPtr(nullptr), showView(false), nextScreen(ScreenType::Reports), changeScreen(false) {
}
void ReportsScreen::init(sf::Font& font, NetworkClient& client) {
    fontPtr = &font;
    clientPtr = &client;
    headerBg.setSize(sf::Vector2f(800, 60));
    headerBg.setPosition(0, 0);
    headerBg.setFillColor(Colors::cardReports);
    string titleStr = "Отчёты по продуктивности";
    titleLabel.create(30, 18, titleStr, font, 22);
    titleLabel.setColor(Colors::textLight);
    reportList.create(30, 80, 350, 400, font);
    generateButton.create(30, 500, 160, 40, "Создать отчёт", font);
    viewButton.create(205, 500, 100, 40, "Открыть", font);
    deleteButton.create(320, 500, 100, 40, "Удалить", font);
    backButton.create(670, 500, 100, 40, "Назад", font);
    messageLabel.create(30, 560, "", font, 14);
    float panelX = 410;
    float panelY = 70;
    float panelWidth = 360;
    float panelHeight = 420;
    viewPanel.create(panelX, panelY, panelWidth, panelHeight);
    viewTitleLabel.create(panelX + 20, panelY + 15, "Недельный отчёт", font, 20);
    viewTitleLabel.setColor(Colors::darkBrown);
    reportContentLabel.create(panelX + 20, panelY + 55, "", font, 14);
    reportContentLabel.setColor(Colors::textDark);
    closeViewButton.create(panelX + 100, panelY + 370, 160, 40, "Закрыть", font);
}
void ReportsScreen::handleEvent(sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (reportList.containsPoint(mousePos)) {
            reportList.handleClick(mousePos);
        }
    }
    if (event.type == sf::Event::MouseWheelScrolled) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (reportList.containsPoint(mousePos)) {
            reportList.handleScroll(event.mouseWheelScroll.delta);
        }
    }
}
void ReportsScreen::update(sf::RenderWindow& window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    if (!showView) {
        if (generateButton.isClicked(mousePos, mousePressed)) {
            generateReport();
        }
        if (viewButton.isClicked(mousePos, mousePressed)) {
            viewReport();
        }
        if (deleteButton.isClicked(mousePos, mousePressed)) {
            deleteReport();
        }
    } else {
        if (closeViewButton.isClicked(mousePos, mousePressed)) {
            showView = false;
        }
    }
    if (backButton.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Main;
        changeScreen = true;
    }
}
void ReportsScreen::draw(sf::RenderWindow& window) {
    window.draw(headerBg);
    titleLabel.draw(window);
    reportList.draw(window);
    generateButton.draw(window);
    viewButton.draw(window);
    deleteButton.draw(window);
    backButton.draw(window);
    messageLabel.draw(window);
    if (showView) {
        viewPanel.draw(window);
        viewTitleLabel.draw(window);
        reportContentLabel.draw(window);
        closeViewButton.draw(window);
    }
}
void ReportsScreen::loadReports() {
    reportList.clearItems();
    ClientRequest req;
    req.action = "report_list";
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        int userReportNum = static_cast<int>(resp.dataList.size());
        for (const auto& report : resp.dataList) {
            string id = report.count("id") ? report.at("id") : "";
            string type = report.count("report_type") ? report.at("report_type") : "";
            string createdAt = report.count("created_at") ? report.at("created_at") : "";
            string title = "Отчёт #" + to_string(userReportNum);
            if (type == "weekly") {
                title = "Недельный отчёт #" + to_string(userReportNum);
            }
            userReportNum--;
            string subtitle = createdAt.substr(0, 16);
            reportList.addItem(id, title, subtitle);
        }
    }
}
void ReportsScreen::generateReport() {
    ClientRequest req;
    req.action = "report_generate";
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        messageLabel.setText("Отчёт создан");
        messageLabel.setColor(Colors::success);
        loadReports();
        string content = "Статистика за неделю:\n\n";
        content += "Создано задач: " + resp.data["tasks_created"] + "\n";
        content += "Выполнено задач: " + resp.data["tasks_completed"] + "\n";
        content += "Проведено встреч: " + resp.data["meetings_held"] + "\n";
        content += "Создано заметок: " + resp.data["notes_created"];
        reportContentLabel.setText(content);
        showView = true;
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}
void ReportsScreen::viewReport() {
    string selectedId = reportList.getSelectedId();
    if (selectedId.empty()) {
        messageLabel.setText("Выберите отчёт");
        messageLabel.setColor(Colors::error);
        return;
    }
    ClientRequest req;
    req.action = "report_get";
    req.data["report_id"] = selectedId;
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        reportContentLabel.setText(resp.data["report_data"]);
        showView = true;
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}
void ReportsScreen::deleteReport() {
    string selectedId = reportList.getSelectedId();
    if (selectedId.empty()) {
        messageLabel.setText("Выберите отчёт");
        messageLabel.setColor(Colors::error);
        return;
    }
    ClientRequest req;
    req.action = "report_delete";
    req.data["report_id"] = selectedId;
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        messageLabel.setText("Отчёт удалён");
        messageLabel.setColor(Colors::success);
        loadReports();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}
ScreenType ReportsScreen::getNextScreen() const {
    return nextScreen;
}
bool ReportsScreen::shouldChangeScreen() const {
    return changeScreen;
}
void ReportsScreen::resetScreenChange() {
    changeScreen = false;
    showView = false;
    messageLabel.setText("");
    loadReports();
}
