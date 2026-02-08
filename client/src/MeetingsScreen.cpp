#include "MeetingsScreen.h"
#include "UIColors.h"
using namespace std;
MeetingsScreen::MeetingsScreen() : fontPtr(nullptr), clientPtr(nullptr), showForm(false), editMode(false), 
    showDetails(false), refreshInterval(5.0f), nextScreen(ScreenType::Meetings), changeScreen(false) {
}
void MeetingsScreen::init(sf::Font& font, NetworkClient& client) {
    fontPtr = &font;
    clientPtr = &client;
    headerBg.setSize(sf::Vector2f(800, 60));
    headerBg.setPosition(0, 0);
    headerBg.setFillColor(Colors::cardMeetings);
    string titleStr = "Совещания ИБ | Планирование";
    titleLabel.create(30, 18, titleStr, font, 20);
    titleLabel.setColor(Colors::textLight);
    meetingList.create(30, 80, 350, 400, font);
    addButton.create(30, 500, 100, 40, "Создать", font);
    editButton.create(145, 500, 100, 40, "Изменить", font);
    deleteButton.create(260, 500, 100, 40, "Удалить", font);
    backButton.create(670, 500, 100, 40, "Назад", font);
    messageLabel.create(30, 560, "", font, 14);
    float detailX = 410;
    float detailY = 70;
    float detailWidth = 360;
    float detailHeight = 420;
    detailPanel.create(detailX, detailY, detailWidth, detailHeight);
    detailTitleLabel.create(detailX + 20, detailY + 15, "Информация о совещании", font, 18);
    detailTitleLabel.setColor(Colors::darkBrown);
    detailDescLabel.create(detailX + 20, detailY + 50, "", font, 13);
    detailTypeLabel.create(detailX + 20, detailY + 110, "", font, 13);
    detailStartLabel.create(detailX + 20, detailY + 140, "", font, 13);
    detailEndLabel.create(detailX + 20, detailY + 170, "", font, 13);
    detailLocationLabel.create(detailX + 20, detailY + 200, "", font, 13);
    detailCreatedLabel.create(detailX + 20, detailY + 230, "", font, 13);
    float formX = 410;
    float formY = 70;
    float formWidth = 360;
    float formHeight = 470;
    formPanel.create(formX, formY, formWidth, formHeight);
    formTitleLabel.create(formX + 20, formY + 10, "Новое совещание ИБ", font, 18);
    formTitleLabel.setColor(Colors::darkBrown);
    meetingNameLabel.create(formX + 20, formY + 40, "Тема совещания:", font, 13);
    meetingNameInput.create(formX + 20, formY + 58, formWidth - 40, 35, "Например: Разбор инцидента", font);
    meetingDescLabel.create(formX + 20, formY + 100, "Повестка:", font, 13);
    meetingDescInput.create(formX + 20, formY + 118, formWidth - 40, 55, "Вопросы для обсуждения", font);
    meetingTypeLabel.create(formX + 20, formY + 180, "Тип совещания:", font, 13);
    meetingTypeDropdown.create(formX + 20, formY + 198, formWidth - 40, 35, font);
    meetingTypeDropdown.addOption("incident", "Разбор инцидента");
    meetingTypeDropdown.addOption("audit", "Аудит безопасности");
    meetingTypeDropdown.addOption("planning", "Планирование защиты");
    meetingTypeDropdown.addOption("training", "Обучение сотрудников");
    meetingTypeDropdown.addOption("compliance", "Комплаенс-проверка");
    meetingTypeDropdown.addOption("risk", "Оценка рисков");
    meetingTypeDropdown.addOption("pentest", "Пентест-отчёт");
    meetingTypeDropdown.addOption("vulnerability", "Анализ уязвимостей");
    startTimeLabel.create(formX + 20, formY + 240, "Начало:", font, 13);
    startTimePicker.create(formX + 20, formY + 258, formWidth - 40, font);
    endTimeLabel.create(formX + 20, formY + 305, "Окончание:", font, 13);
    endTimePicker.create(formX + 20, formY + 323, formWidth - 40, font);
    locationLabel.create(formX + 20, formY + 370, "Место проведения:", font, 13);
    locationDropdown.create(formX + 20, formY + 388, formWidth - 40, 35, font);
    locationDropdown.addOption("room1", "Переговорная 1");
    locationDropdown.addOption("room2", "Переговорная 2");
    locationDropdown.addOption("room3", "Переговорная 3");
    locationDropdown.addOption("soc", "Центр мониторинга (SOC)");
    locationDropdown.addOption("server", "Серверная");
    locationDropdown.addOption("online", "Онлайн (видеосвязь)");
    locationDropdown.addOption("director", "Кабинет директора");
    locationDropdown.addOption("training", "Учебный класс");
    saveButton.create(formX + 20, formY + 430, 150, 40, "Сохранить", font);
    cancelButton.create(formX + 180, formY + 430, 150, 40, "Отмена", font);
    refreshClock.restart();
}
void MeetingsScreen::collapseAllDropdowns() {
    meetingTypeDropdown.collapse();
    startTimePicker.collapse();
    endTimePicker.collapse();
    locationDropdown.collapse();
}
void MeetingsScreen::handleEvent(sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (meetingList.containsPoint(mousePos)) {
            meetingList.handleClick(mousePos);
            string selectedId = meetingList.getSelectedId();
            if (!selectedId.empty() && !showForm) {
                showMeetingDetails(selectedId);
            }
        }
        if (showForm) {
            meetingNameInput.setFocused(false);
            meetingDescInput.setFocused(false);
            if (meetingNameInput.containsPoint(mousePos)) {
                collapseAllDropdowns();
                meetingNameInput.setFocused(true);
            } else if (meetingDescInput.containsPoint(mousePos)) {
                collapseAllDropdowns();
                meetingDescInput.setFocused(true);
            } else if (meetingTypeDropdown.containsPoint(mousePos)) {
                startTimePicker.collapse();
                endTimePicker.collapse();
                locationDropdown.collapse();
                meetingTypeDropdown.handleClick(mousePos);
            } else if (startTimePicker.containsPoint(mousePos)) {
                meetingTypeDropdown.collapse();
                endTimePicker.collapse();
                locationDropdown.collapse();
                startTimePicker.handleClick(mousePos);
            } else if (endTimePicker.containsPoint(mousePos)) {
                meetingTypeDropdown.collapse();
                startTimePicker.collapse();
                locationDropdown.collapse();
                endTimePicker.handleClick(mousePos);
            } else if (locationDropdown.containsPoint(mousePos)) {
                meetingTypeDropdown.collapse();
                startTimePicker.collapse();
                endTimePicker.collapse();
                locationDropdown.handleClick(mousePos);
            } else {
                collapseAllDropdowns();
            }
        }
    }
    
    
    if (event.type == sf::Event::MouseMoved && showForm) {
        sf::Vector2i mousePos(event.mouseMove.x, event.mouseMove.y);
        meetingTypeDropdown.handleMouseMove(mousePos);
        locationDropdown.handleMouseMove(mousePos);
        startTimePicker.handleMouseMove(mousePos);
        endTimePicker.handleMouseMove(mousePos);
    }
    
    
    if (event.type == sf::Event::MouseButtonReleased) {
        meetingTypeDropdown.handleMouseRelease();
        locationDropdown.handleMouseRelease();
        startTimePicker.handleMouseRelease();
        endTimePicker.handleMouseRelease();
    }
    
    if (event.type == sf::Event::MouseWheelScrolled) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        bool handled = false;
        if (showForm) {
            if (meetingTypeDropdown.isExpanded()) {
                meetingTypeDropdown.handleScroll(event.mouseWheelScroll.delta);
                handled = true;
            } else if (locationDropdown.isExpanded()) {
                locationDropdown.handleScroll(event.mouseWheelScroll.delta);
                handled = true;
            }
        }
        if (!handled && meetingList.containsPoint(mousePos)) {
            meetingList.handleScroll(event.mouseWheelScroll.delta);
        }
    }
    if (event.type == sf::Event::TextEntered && showForm) {
        meetingNameInput.handleEvent(event);
        meetingDescInput.handleEvent(event);
    }
}
void MeetingsScreen::update(sf::RenderWindow& window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    if (refreshClock.getElapsedTime().asSeconds() >= refreshInterval) {
        loadMeetings();
        refreshClock.restart();
    }
    if (!showForm) {
        if (addButton.isClicked(mousePos, mousePressed)) {
            showDetails = false;
            showMeetingForm(false);
        }
        if (editButton.isClicked(mousePos, mousePressed)) {
            string selectedId = meetingList.getSelectedId();
            if (!selectedId.empty()) {
                editMeetingId = selectedId;
                ClientRequest req;
                req.action = "meeting_get";
                req.data["meeting_id"] = selectedId;
                ClientResponse resp = clientPtr->sendRequest(req);
                if (resp.success) {
                    meetingNameInput.setText(resp.data["title"]);
                    meetingDescInput.setText(resp.data["description"]);
                    startTimePicker.setDateTime(resp.data["start_time"]);
                    endTimePicker.setDateTime(resp.data["end_time"]);
                    showDetails = false;
                    showMeetingForm(true);
                } else {
                    messageLabel.setText(resp.message);
                    messageLabel.setColor(Colors::error);
                }
            } else {
                messageLabel.setText("Выберите совещание");
                messageLabel.setColor(Colors::error);
            }
        }
        if (deleteButton.isClicked(mousePos, mousePressed)) {
            deleteMeeting();
        }
    } else {
        
        bool dropdownActive = meetingTypeDropdown.isExpanded() || locationDropdown.isExpanded() || 
                              startTimePicker.isExpanded() || endTimePicker.isExpanded() ||
                              meetingTypeDropdown.isDraggingScrollbar() || locationDropdown.isDraggingScrollbar() ||
                              startTimePicker.isDraggingScrollbar() || endTimePicker.isDraggingScrollbar() ||
                              meetingTypeDropdown.wasRecentlyDragging() || locationDropdown.wasRecentlyDragging() ||
                              startTimePicker.wasRecentlyDragging() || endTimePicker.wasRecentlyDragging();
        
        if (!dropdownActive && saveButton.isClicked(mousePos, mousePressed)) {
            collapseAllDropdowns();
            if (editMode) {
                updateMeeting();
            } else {
                createMeeting();
            }
        }
        if (!dropdownActive && cancelButton.isClicked(mousePos, mousePressed)) {
            collapseAllDropdowns();
            hideMeetingForm();
        }
        
        
        meetingTypeDropdown.clearDragFlag();
        locationDropdown.clearDragFlag();
        startTimePicker.clearDragFlag();
        endTimePicker.clearDragFlag();
    }
    if (backButton.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Main;
        changeScreen = true;
    }
}
void MeetingsScreen::draw(sf::RenderWindow& window) {
    window.draw(headerBg);
    titleLabel.draw(window);
    meetingList.draw(window);
    addButton.draw(window);
    editButton.draw(window);
    deleteButton.draw(window);
    backButton.draw(window);
    messageLabel.draw(window);
    if (showForm) {
        formPanel.draw(window);
        formTitleLabel.draw(window);
        meetingNameLabel.draw(window);
        meetingNameInput.draw(window);
        meetingDescLabel.draw(window);
        meetingDescInput.draw(window);
        meetingTypeLabel.draw(window);
        startTimeLabel.draw(window);
        endTimeLabel.draw(window);
        locationLabel.draw(window);
        saveButton.draw(window);
        cancelButton.draw(window);
        meetingTypeDropdown.drawBase(window);
        startTimePicker.drawBase(window);
        endTimePicker.drawBase(window);
        locationDropdown.drawBase(window);
        meetingTypeDropdown.drawExpanded(window);
        startTimePicker.drawExpanded(window);
        endTimePicker.drawExpanded(window);
        locationDropdown.drawExpanded(window);
    } else if (showDetails) {
        detailPanel.draw(window);
        detailTitleLabel.draw(window);
        detailDescLabel.draw(window);
        detailTypeLabel.draw(window);
        detailStartLabel.draw(window);
        detailEndLabel.draw(window);
        detailLocationLabel.draw(window);
        detailCreatedLabel.draw(window);
    }
}
void MeetingsScreen::showMeetingDetails(const string& meetingId) {
    if (meetingId == currentDetailId && showDetails) return;
    ClientRequest req;
    req.action = "meeting_get";
    req.data["meeting_id"] = meetingId;
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        currentDetailId = meetingId;
        showDetails = true;
        string title = resp.data.count("title") ? resp.data["title"] : "";
        string desc = resp.data.count("description") ? resp.data["description"] : "";
        string startTime = resp.data.count("start_time") ? resp.data["start_time"] : "";
        string endTime = resp.data.count("end_time") ? resp.data["end_time"] : "";
        string location = resp.data.count("location") ? resp.data["location"] : "";
        string created = resp.data.count("created_at") ? resp.data["created_at"] : "";
        detailTitleLabel.setText(title);
        detailDescLabel.setText("Повестка: " + (desc.empty() ? "-" : desc));
        detailTypeLabel.setText("Тип: Совещание ИБ");
        detailStartLabel.setText("Начало: " + (startTime.empty() ? "-" : startTime));
        detailEndLabel.setText("Окончание: " + (endTime.empty() ? "-" : endTime));
        detailLocationLabel.setText("Место: " + (location.empty() ? "-" : location));
        detailCreatedLabel.setText("Создано: " + (created.empty() ? "-" : created.substr(0, 16)));
    }
}
void MeetingsScreen::loadMeetings() {
    meetingList.clearItems();
    ClientRequest req;
    req.action = "meeting_list";
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        for (const auto& meeting : resp.dataList) {
            string id = meeting.count("id") ? meeting.at("id") : "";
            string title = meeting.count("title") ? meeting.at("title") : "";
            string startTime = meeting.count("start_time") ? meeting.at("start_time") : "";
            string location = meeting.count("location") ? meeting.at("location") : "";
            string subtitle = startTime.length() >= 16 ? startTime.substr(0, 16) : startTime;
            if (!location.empty()) {
                subtitle += " | " + location;
            }
            meetingList.addItem(id, title, subtitle);
        }
    }
}
void MeetingsScreen::createMeeting() {
    string name = meetingNameInput.getText();
    if (name.empty()) {
        messageLabel.setText("Введите тему совещания");
        messageLabel.setColor(Colors::error);
        return;
    }
    ClientRequest req;
    req.action = "meeting_create";
    req.data["title"] = name;
    req.data["description"] = meetingDescInput.getText();
    req.data["start_time"] = startTimePicker.getDateTime();
    req.data["end_time"] = endTimePicker.getDateTime();
    req.data["location"] = locationDropdown.getSelectedText();
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        messageLabel.setText("Совещание создано");
        messageLabel.setColor(Colors::success);
        hideMeetingForm();
        loadMeetings();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}
void MeetingsScreen::updateMeeting() {
    string name = meetingNameInput.getText();
    if (name.empty()) {
        messageLabel.setText("Введите тему совещания");
        messageLabel.setColor(Colors::error);
        return;
    }
    ClientRequest req;
    req.action = "meeting_update";
    req.data["meeting_id"] = editMeetingId;
    req.data["title"] = name;
    req.data["description"] = meetingDescInput.getText();
    req.data["start_time"] = startTimePicker.getDateTime();
    req.data["end_time"] = endTimePicker.getDateTime();
    req.data["location"] = locationDropdown.getSelectedText();
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        messageLabel.setText("Совещание обновлено");
        messageLabel.setColor(Colors::success);
        hideMeetingForm();
        loadMeetings();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}
void MeetingsScreen::deleteMeeting() {
    string selectedId = meetingList.getSelectedId();
    if (selectedId.empty()) {
        messageLabel.setText("Выберите совещание");
        messageLabel.setColor(Colors::error);
        return;
    }
    ClientRequest req;
    req.action = "meeting_delete";
    req.data["meeting_id"] = selectedId;
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        messageLabel.setText("Совещание удалено");
        messageLabel.setColor(Colors::success);
        showDetails = false;
        currentDetailId.clear();
        loadMeetings();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}
void MeetingsScreen::showMeetingForm(bool isEdit) {
    showForm = true;
    editMode = isEdit;
    collapseAllDropdowns();
    if (isEdit) {
        formTitleLabel.setText("Редактирование совещания");
    } else {
        formTitleLabel.setText("Новое совещание ИБ");
        meetingNameInput.clear();
        meetingDescInput.clear();
        meetingTypeDropdown.setSelectedIndex(0);
        locationDropdown.setSelectedIndex(0);
    }
}
void MeetingsScreen::hideMeetingForm() {
    showForm = false;
    editMode = false;
    editMeetingId.clear();
    meetingNameInput.setFocused(false);
    meetingDescInput.setFocused(false);
    collapseAllDropdowns();
}
ScreenType MeetingsScreen::getNextScreen() const {
    return nextScreen;
}
bool MeetingsScreen::shouldChangeScreen() const {
    return changeScreen;
}
void MeetingsScreen::resetScreenChange() {
    changeScreen = false;
    showForm = false;
    editMode = false;
    showDetails = false;
    currentDetailId.clear();
    messageLabel.setText("");
    loadMeetings();
    refreshClock.restart();
}
