#include "NotesScreen.h"
#include "UIColors.h"
using namespace std;
NotesScreen::NotesScreen() : fontPtr(nullptr), clientPtr(nullptr), showForm(false), editMode(false), 
    showDetails(false), refreshInterval(5.0f), nextScreen(ScreenType::Notes), changeScreen(false) {
}
void NotesScreen::init(sf::Font& font, NetworkClient& client) {
    fontPtr = &font;
    clientPtr = &client;
    headerBg.setSize(sf::Vector2f(800, 60));
    headerBg.setPosition(0, 0);
    headerBg.setFillColor(Colors::cardNotes);
    string titleStr = "Инциденты и записи ИБ";
    titleLabel.create(30, 18, titleStr, font, 22);
    titleLabel.setColor(Colors::textLight);
    noteList.create(30, 80, 350, 400, font);
    addButton.create(30, 500, 100, 40, "Добавить", font);
    editButton.create(145, 500, 100, 40, "Изменить", font);
    deleteButton.create(260, 500, 100, 40, "Удалить", font);
    backButton.create(670, 500, 100, 40, "Назад", font);
    messageLabel.create(30, 560, "", font, 14);
    float detailX = 410;
    float detailY = 70;
    float detailWidth = 360;
    float detailHeight = 420;
    detailPanel.create(detailX, detailY, detailWidth, detailHeight);
    detailTitleLabel.create(detailX + 20, detailY + 15, "Информация о заметке", font, 18);
    detailTitleLabel.setColor(Colors::darkBrown);
    detailContentLabel.create(detailX + 20, detailY + 60, "", font, 14);
    detailCreatedLabel.create(detailX + 20, detailY + 200, "", font, 14);
    detailUpdatedLabel.create(detailX + 20, detailY + 230, "", font, 14);
    float formX = 410;
    float formY = 70;
    float formWidth = 360;
    float formHeight = 320;
    formPanel.create(formX, formY, formWidth, formHeight);
    formTitleLabel.create(formX + 20, formY + 15, "Новая заметка", font, 20);
    formTitleLabel.setColor(Colors::darkBrown);
    noteNameLabel.create(formX + 20, formY + 55, "Название:", font, 14);
    noteNameInput.create(formX + 20, formY + 75, formWidth - 40, 40, "Название заметки", font);
    noteContentLabel.create(formX + 20, formY + 130, "Содержание:", font, 14);
    noteContentInput.create(formX + 20, formY + 150, formWidth - 40, 80, "Текст заметки или описание инцидента", font);
    saveButton.create(formX + 20, formY + 265, 150, 40, "Сохранить", font);
    cancelButton.create(formX + 180, formY + 265, 150, 40, "Отмена", font);
    refreshClock.restart();
}
void NotesScreen::handleEvent(sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (noteList.containsPoint(mousePos)) {
            noteList.handleClick(mousePos);
            string selectedId = noteList.getSelectedId();
            if (!selectedId.empty() && !showForm) {
                showNoteDetails(selectedId);
            }
        }
        if (showForm) {
            noteNameInput.setFocused(false);
            noteContentInput.setFocused(false);
            if (noteNameInput.containsPoint(mousePos)) {
                noteNameInput.setFocused(true);
            } else if (noteContentInput.containsPoint(mousePos)) {
                noteContentInput.setFocused(true);
            }
        }
    }
    if (event.type == sf::Event::MouseWheelScrolled) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (noteList.containsPoint(mousePos)) {
            noteList.handleScroll(event.mouseWheelScroll.delta);
        }
    }
    if (event.type == sf::Event::TextEntered && showForm) {
        noteNameInput.handleEvent(event);
        noteContentInput.handleEvent(event);
    }
}
void NotesScreen::update(sf::RenderWindow& window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    if (refreshClock.getElapsedTime().asSeconds() >= refreshInterval) {
        loadNotes();
        refreshClock.restart();
    }
    if (!showForm) {
        if (addButton.isClicked(mousePos, mousePressed)) {
            showDetails = false;
            showNoteForm(false);
        }
        if (editButton.isClicked(mousePos, mousePressed)) {
            string selectedId = noteList.getSelectedId();
            if (!selectedId.empty()) {
                editNoteId = selectedId;
                ClientRequest req;
                req.action = "note_get";
                req.data["note_id"] = selectedId;
                ClientResponse resp = clientPtr->sendRequest(req);
                if (resp.success) {
                    noteNameInput.setText(resp.data["title"]);
                    noteContentInput.setText(resp.data["content"]);
                    showDetails = false;
                    showNoteForm(true);
                } else {
                    messageLabel.setText(resp.message);
                    messageLabel.setColor(Colors::error);
                }
            } else {
                messageLabel.setText("Выберите заметку");
                messageLabel.setColor(Colors::error);
            }
        }
        if (deleteButton.isClicked(mousePos, mousePressed)) {
            deleteNote();
        }
    } else {
        if (saveButton.isClicked(mousePos, mousePressed)) {
            if (editMode) {
                updateNote();
            } else {
                createNote();
            }
        }
        if (cancelButton.isClicked(mousePos, mousePressed)) {
            hideNoteForm();
        }
    }
    if (backButton.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Main;
        changeScreen = true;
    }
}
void NotesScreen::draw(sf::RenderWindow& window) {
    window.draw(headerBg);
    titleLabel.draw(window);
    noteList.draw(window);
    addButton.draw(window);
    editButton.draw(window);
    deleteButton.draw(window);
    backButton.draw(window);
    messageLabel.draw(window);
    if (showForm) {
        formPanel.draw(window);
        formTitleLabel.draw(window);
        noteNameLabel.draw(window);
        noteNameInput.draw(window);
        noteContentLabel.draw(window);
        noteContentInput.draw(window);
        saveButton.draw(window);
        cancelButton.draw(window);
    } else if (showDetails) {
        detailPanel.draw(window);
        detailTitleLabel.draw(window);
        detailContentLabel.draw(window);
        detailCreatedLabel.draw(window);
        detailUpdatedLabel.draw(window);
    }
}
void NotesScreen::showNoteDetails(const string& noteId) {
    if (noteId == currentDetailId && showDetails) return;
    ClientRequest req;
    req.action = "note_get";
    req.data["note_id"] = noteId;
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        currentDetailId = noteId;
        showDetails = true;
        string title = resp.data.count("title") ? resp.data["title"] : "";
        string content = resp.data.count("content") ? resp.data["content"] : "";
        string created = resp.data.count("created_at") ? resp.data["created_at"] : "";
        string updated = resp.data.count("updated_at") ? resp.data["updated_at"] : "";
        detailTitleLabel.setText(title);
        detailContentLabel.setText("Содержание:\n" + (content.empty() ? "—" : content));
        detailCreatedLabel.setText("Создано: " + (created.empty() ? "—" : created.substr(0, 16)));
        detailUpdatedLabel.setText("Обновлено: " + (updated.empty() ? "—" : updated.substr(0, 16)));
    }
}
void NotesScreen::loadNotes() {
    noteList.clearItems();
    ClientRequest req;
    req.action = "note_list";
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        for (const auto& note : resp.dataList) {
            string id = note.count("id") ? note.at("id") : "";
            string title = note.count("title") ? note.at("title") : "";
            string content = note.count("content") ? note.at("content") : "";
            string createdAt = note.count("created_at") ? note.at("created_at") : "";
            string subtitle = content.length() > 40 ? content.substr(0, 40) + "..." : content;
            noteList.addItem(id, title, subtitle);
        }
    }
}
void NotesScreen::createNote() {
    string name = noteNameInput.getText();
    if (name.empty()) {
        messageLabel.setText("Введите название заметки");
        messageLabel.setColor(Colors::error);
        return;
    }
    ClientRequest req;
    req.action = "note_create";
    req.data["title"] = name;
    req.data["content"] = noteContentInput.getText();
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        messageLabel.setText("Заметка создана");
        messageLabel.setColor(Colors::success);
        hideNoteForm();
        loadNotes();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}
void NotesScreen::updateNote() {
    string name = noteNameInput.getText();
    if (name.empty()) {
        messageLabel.setText("Введите название заметки");
        messageLabel.setColor(Colors::error);
        return;
    }
    ClientRequest req;
    req.action = "note_update";
    req.data["note_id"] = editNoteId;
    req.data["title"] = name;
    req.data["content"] = noteContentInput.getText();
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        messageLabel.setText("Заметка обновлена");
        messageLabel.setColor(Colors::success);
        hideNoteForm();
        loadNotes();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}
void NotesScreen::deleteNote() {
    string selectedId = noteList.getSelectedId();
    if (selectedId.empty()) {
        messageLabel.setText("Выберите заметку");
        messageLabel.setColor(Colors::error);
        return;
    }
    ClientRequest req;
    req.action = "note_delete";
    req.data["note_id"] = selectedId;
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        messageLabel.setText("Заметка удалена");
        messageLabel.setColor(Colors::success);
        showDetails = false;
        currentDetailId.clear();
        loadNotes();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}
void NotesScreen::showNoteForm(bool isEdit) {
    showForm = true;
    editMode = isEdit;
    if (isEdit) {
        formTitleLabel.setText("Редактирование заметки");
    } else {
        formTitleLabel.setText("Новая заметка");
        noteNameInput.clear();
        noteContentInput.clear();
    }
}
void NotesScreen::hideNoteForm() {
    showForm = false;
    editMode = false;
    editNoteId.clear();
    noteNameInput.setFocused(false);
    noteContentInput.setFocused(false);
}
ScreenType NotesScreen::getNextScreen() const {
    return nextScreen;
}
bool NotesScreen::shouldChangeScreen() const {
    return changeScreen;
}
void NotesScreen::resetScreenChange() {
    changeScreen = false;
    showForm = false;
    editMode = false;
    showDetails = false;
    currentDetailId.clear();
    messageLabel.setText("");
    loadNotes();
    refreshClock.restart();
}
