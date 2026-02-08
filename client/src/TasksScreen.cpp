#include "TasksScreen.h"
#include "UIColors.h"

using namespace std;

TasksScreen::TasksScreen() : fontPtr(nullptr), clientPtr(nullptr), showForm(false), editMode(false), 
    showDetails(false), refreshInterval(5.0f), nextScreen(ScreenType::Tasks), changeScreen(false) {
}

void TasksScreen::init(sf::Font& font, NetworkClient& client) {
    fontPtr = &font;
    clientPtr = &client;
    
    headerBg.setSize(sf::Vector2f(800, 60));
    headerBg.setPosition(0, 0);
    headerBg.setFillColor(Colors::cardTasks);
    
    string titleStr = "Задачи ИБ | Управление инцидентами";
    titleLabel.create(30, 18, titleStr, font, 20);
    titleLabel.setColor(Colors::textLight);
    
    taskList.create(30, 80, 350, 400, font);
    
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
    detailTitleLabel.create(detailX + 20, detailY + 15, "Информация о задаче", font, 18);
    detailTitleLabel.setColor(Colors::darkBrown);
    
    detailDescLabel.create(detailX + 20, detailY + 50, "", font, 13);
    detailCategoryLabel.create(detailX + 20, detailY + 120, "", font, 13);
    detailPriorityLabel.create(detailX + 20, detailY + 150, "", font, 13);
    detailStatusLabel.create(detailX + 20, detailY + 180, "", font, 13);
    detailDeadlineLabel.create(detailX + 20, detailY + 210, "", font, 13);
    detailCreatedLabel.create(detailX + 20, detailY + 240, "", font, 13);

    float formX = 410;
    float formY = 70;
    float formWidth = 360;
    float formHeight = 470;
    
    formPanel.create(formX, formY, formWidth, formHeight);
    
    formTitleLabel.create(formX + 20, formY + 10, "Новая задача ИБ", font, 18);
    formTitleLabel.setColor(Colors::darkBrown);
    
    taskNameLabel.create(formX + 20, formY + 40, "Название задачи:", font, 13);
    taskNameInput.create(formX + 20, formY + 58, formWidth - 40, 35, "Например: Аудит доступа", font);
    
    taskDescLabel.create(formX + 20, formY + 100, "Описание:", font, 13);
    taskDescInput.create(formX + 20, formY + 118, formWidth - 40, 55, "Детали задачи", font);

    categoryLabel.create(formX + 20, formY + 180, "Категория ИБ:", font, 13);
    categoryDropdown.create(formX + 20, formY + 198, formWidth - 40, 35, font);
    categoryDropdown.addOption("audit", "Аудит безопасности");
    categoryDropdown.addOption("incident", "Реагирование на инцидент");
    categoryDropdown.addOption("policy", "Разработка политик");
    categoryDropdown.addOption("training", "Обучение персонала");
    categoryDropdown.addOption("compliance", "Комплекс и соответствие");
    categoryDropdown.addOption("vulnerability", "Управление уязвимостями");
    categoryDropdown.addOption("access", "Контроль доступа");
    categoryDropdown.addOption("monitoring", "Мониторинг угроз");
    
    priorityLabel.create(formX + 20, formY + 240, "Критичность:", font, 13);
    priorityDropdown.create(formX + 20, formY + 258, (formWidth - 50) / 2, 35, font);
    priorityDropdown.addOption("1", "Информационная");
    priorityDropdown.addOption("2", "Низкая");
    priorityDropdown.addOption("3", "Средняя");
    priorityDropdown.addOption("4", "Высокая");
    priorityDropdown.addOption("5", "Критическая");
    priorityDropdown.addOption("6", "Экстренная");
    
    statusLabel.create(formX + 20 + (formWidth - 50) / 2 + 10, formY + 240, "Статус:", font, 13);
    statusDropdown.create(formX + 20 + (formWidth - 50) / 2 + 10, formY + 258, (formWidth - 50) / 2, 35, font);
    statusDropdown.addOption("new", "Новая");
    statusDropdown.addOption("pending", "Ожидает");
    statusDropdown.addOption("in_progress", "В работе");
    statusDropdown.addOption("review", "На проверке");
    statusDropdown.addOption("completed", "Выполнено");
    statusDropdown.addOption("escalated", "Эскалировано");
    
    deadlineLabel.create(formX + 20, formY + 300, "Срок выполнения:", font, 13);
    deadlinePicker.create(formX + 20, formY + 318, formWidth - 40, font);
    
    saveButton.create(formX + 20, formY + 420, 150, 40, "Сохранить", font);
    cancelButton.create(formX + 180, formY + 420, 150, 40, "Отмена", font);
    
    refreshClock.restart();
}

void TasksScreen::collapseAllDropdowns() {
    categoryDropdown.collapse();
    priorityDropdown.collapse();
    statusDropdown.collapse();
    deadlinePicker.collapse();
}

void TasksScreen::handleEvent(sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        
        if (taskList.containsPoint(mousePos)) {
            taskList.handleClick(mousePos);
            string selectedId = taskList.getSelectedId();
            if (!selectedId.empty() && !showForm) {
                showTaskDetails(selectedId);
            }
        }
        
        if (showForm) {
            taskNameInput.setFocused(false);
            taskDescInput.setFocused(false);
            
            if (taskNameInput.containsPoint(mousePos)) {
                collapseAllDropdowns();
                taskNameInput.setFocused(true);
            } else if (taskDescInput.containsPoint(mousePos)) {
                collapseAllDropdowns();
                taskDescInput.setFocused(true);
            } else if (categoryDropdown.containsPoint(mousePos)) {
                priorityDropdown.collapse();
                statusDropdown.collapse();
                deadlinePicker.collapse();
                categoryDropdown.handleClick(mousePos);
            } else if (priorityDropdown.containsPoint(mousePos)) {
                categoryDropdown.collapse();
                statusDropdown.collapse();
                deadlinePicker.collapse();
                priorityDropdown.handleClick(mousePos);
            } else if (statusDropdown.containsPoint(mousePos)) {
                categoryDropdown.collapse();
                priorityDropdown.collapse();
                deadlinePicker.collapse();
                statusDropdown.handleClick(mousePos);
            } else if (deadlinePicker.containsPoint(mousePos)) {
                categoryDropdown.collapse();
                priorityDropdown.collapse();
                statusDropdown.collapse();
                deadlinePicker.handleClick(mousePos);
            } else {
                collapseAllDropdowns();
            }
        }
    }
    
    
    if (event.type == sf::Event::MouseMoved && showForm) {
        sf::Vector2i mousePos(event.mouseMove.x, event.mouseMove.y);
        categoryDropdown.handleMouseMove(mousePos);
        priorityDropdown.handleMouseMove(mousePos);
        statusDropdown.handleMouseMove(mousePos);
        deadlinePicker.handleMouseMove(mousePos);
    }
    
    
    if (event.type == sf::Event::MouseButtonReleased) {
        categoryDropdown.handleMouseRelease();
        priorityDropdown.handleMouseRelease();
        statusDropdown.handleMouseRelease();
        deadlinePicker.handleMouseRelease();
    }
    
    if (event.type == sf::Event::MouseWheelScrolled) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        bool handled = false;
        if (showForm) {
            if (categoryDropdown.isExpanded()) {
                categoryDropdown.handleScroll(event.mouseWheelScroll.delta);
                handled = true;
            } else if (priorityDropdown.isExpanded()) {
                priorityDropdown.handleScroll(event.mouseWheelScroll.delta);
                handled = true;
            } else if (statusDropdown.isExpanded()) {
                statusDropdown.handleScroll(event.mouseWheelScroll.delta);
                handled = true;
            }
        }
        if (!handled && taskList.containsPoint(mousePos)) {
            taskList.handleScroll(event.mouseWheelScroll.delta);
        }
    }
    
    if (event.type == sf::Event::TextEntered && showForm) {
        taskNameInput.handleEvent(event);
        taskDescInput.handleEvent(event);
    }
}

void TasksScreen::update(sf::RenderWindow& window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    
    if (refreshClock.getElapsedTime().asSeconds() >= refreshInterval) {
        loadTasks();
        refreshClock.restart();
    }
    
    if (!showForm) {
        if (addButton.isClicked(mousePos, mousePressed)) {
            showDetails = false;
            showTaskForm(false);
        }
        
        if (editButton.isClicked(mousePos, mousePressed)) {
            string selectedId = taskList.getSelectedId();
            if (!selectedId.empty()) {
                editTaskId = selectedId;
                
                ClientRequest req;
                req.action = "task_get";
                req.data["task_id"] = selectedId;
                ClientResponse resp = clientPtr->sendRequest(req);
                
                if (resp.success) {
                    taskNameInput.setText(resp.data["title"]);
                    taskDescInput.setText(resp.data["description"]);

                    string priority = resp.data["priority"];
                    if (priority == "1") priorityDropdown.setSelectedIndex(0);
                    else if (priority == "2") priorityDropdown.setSelectedIndex(1);
                    else if (priority == "3") priorityDropdown.setSelectedIndex(2);
                    else if (priority == "4") priorityDropdown.setSelectedIndex(3);
                    else if (priority == "5") priorityDropdown.setSelectedIndex(4);
                    
                    string status = resp.data["status"];
                    if (status == "pending") statusDropdown.setSelectedIndex(0);
                    else if (status == "in_progress") statusDropdown.setSelectedIndex(1);
                    else if (status == "review") statusDropdown.setSelectedIndex(2);
                    else if (status == "completed") statusDropdown.setSelectedIndex(3);
                    else if (status == "escalated") statusDropdown.setSelectedIndex(4);
                    
                    deadlinePicker.setDateTime(resp.data["deadline"]);
                    
                    showDetails = false;
                    showTaskForm(true);
                } else {
                    messageLabel.setText(resp.message);
                    messageLabel.setColor(Colors::error);
                }
            } else {
                messageLabel.setText("Выберите задачу");
                messageLabel.setColor(Colors::error);
            }
        }
        
        if (deleteButton.isClicked(mousePos, mousePressed)) {
            deleteTask();
        }
    } else {
        
        bool dropdownActive = categoryDropdown.isExpanded() || priorityDropdown.isExpanded() || 
                              statusDropdown.isExpanded() || deadlinePicker.isExpanded() ||
                              categoryDropdown.isDraggingScrollbar() || priorityDropdown.isDraggingScrollbar() ||
                              statusDropdown.isDraggingScrollbar() || deadlinePicker.isDraggingScrollbar() ||
                              categoryDropdown.wasRecentlyDragging() || priorityDropdown.wasRecentlyDragging() ||
                              statusDropdown.wasRecentlyDragging() || deadlinePicker.wasRecentlyDragging();
        
        if (!dropdownActive && saveButton.isClicked(mousePos, mousePressed)) {
            collapseAllDropdowns();
            if (editMode) {
                updateTask();
            } else {
                createTask();
            }
        }
        
        if (!dropdownActive && cancelButton.isClicked(mousePos, mousePressed)) {
            collapseAllDropdowns();
            hideTaskForm();
        }
        
        
        categoryDropdown.clearDragFlag();
        priorityDropdown.clearDragFlag();
        statusDropdown.clearDragFlag();
        deadlinePicker.clearDragFlag();
    }
    
    if (backButton.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Main;
        changeScreen = true;
    }
}

void TasksScreen::draw(sf::RenderWindow& window) {
    window.draw(headerBg);
    titleLabel.draw(window);
    taskList.draw(window);
    addButton.draw(window);
    editButton.draw(window);
    deleteButton.draw(window);
    backButton.draw(window);
    messageLabel.draw(window);
    
    if (showForm) {
        formPanel.draw(window);
        formTitleLabel.draw(window);
        taskNameLabel.draw(window);
        taskNameInput.draw(window);
        taskDescLabel.draw(window);
        taskDescInput.draw(window);
        categoryLabel.draw(window);
        priorityLabel.draw(window);
        statusLabel.draw(window);
        deadlineLabel.draw(window);
        saveButton.draw(window);
        cancelButton.draw(window);
        
        categoryDropdown.drawBase(window);
        priorityDropdown.drawBase(window);
        statusDropdown.drawBase(window);
        deadlinePicker.drawBase(window);
        
        categoryDropdown.drawExpanded(window);
        priorityDropdown.drawExpanded(window);
        statusDropdown.drawExpanded(window);
        deadlinePicker.drawExpanded(window);
    } else if (showDetails) {
        detailPanel.draw(window);
        detailTitleLabel.draw(window);
        detailDescLabel.draw(window);
        detailCategoryLabel.draw(window);
        detailPriorityLabel.draw(window);
        detailStatusLabel.draw(window);
        detailDeadlineLabel.draw(window);
        detailCreatedLabel.draw(window);
    }
}

void TasksScreen::showTaskDetails(const string& taskId) {
    if (taskId == currentDetailId && showDetails) return;
    
    ClientRequest req;
    req.action = "task_get";
    req.data["task_id"] = taskId;
    ClientResponse resp = clientPtr->sendRequest(req);
    
    if (resp.success) {
        currentDetailId = taskId;
        showDetails = true;
        
        string title = resp.data.count("title") ? resp.data["title"] : "";
        string desc = resp.data.count("description") ? resp.data["description"] : "";
        string priority = resp.data.count("priority") ? resp.data["priority"] : "";
        string status = resp.data.count("status") ? resp.data["status"] : "";
        string deadline = resp.data.count("deadline") ? resp.data["deadline"] : "";
        string created = resp.data.count("created_at") ? resp.data["created_at"] : "";
        
        detailTitleLabel.setText(title);
        detailDescLabel.setText("Описание: " + (desc.empty() ? "-" : desc));
        detailCategoryLabel.setText("Категория: Задача ИБ");
        
        string prioText = "Критичность: ";
        if (priority == "1") prioText += "Низкая";
        else if (priority == "2") prioText += "Средняя";
        else if (priority == "3") prioText += "Высокая";
        else if (priority == "4") prioText += "Критическая";
        else if (priority == "5") prioText += "Экстренная";
        else prioText += priority;
        detailPriorityLabel.setText(prioText);
        
        string statusText = "Статус: ";
        if (status == "pending") statusText += "Ожидает";
        else if (status == "in_progress") statusText += "В работе";
        else if (status == "review") statusText += "На проверке";
        else if (status == "completed") statusText += "Выполнено";
        else if (status == "escalated") statusText += "Эскалировано";
        else statusText += status;
        detailStatusLabel.setText(statusText);
        
        detailDeadlineLabel.setText("Срок: " + (deadline.empty() ? "-" : deadline));
        detailCreatedLabel.setText("Создано: " + (created.empty() ? "-" : created.substr(0, 16)));
    }
}

void TasksScreen::loadTasks() {
    taskList.clearItems();
    
    ClientRequest req;
    req.action = "task_list";
    ClientResponse resp = clientPtr->sendRequest(req);
    
    if (resp.success) {
        for (const auto& task : resp.dataList) {
            string id = task.count("id") ? task.at("id") : "";
            string title = task.count("title") ? task.at("title") : "";
            string status = task.count("status") ? task.at("status") : "";
            string priority = task.count("priority") ? task.at("priority") : "";
            string deadline = task.count("deadline") ? task.at("deadline") : "";
            
            string statusRu = status;
            if (status == "pending") statusRu = "Ожидает";
            else if (status == "in_progress") statusRu = "В работе";
            else if (status == "review") statusRu = "Проверка";
            else if (status == "completed") statusRu = "Готово";
            else if (status == "escalated") statusRu = "Эскалация";
            
            string subtitle = "Критичность: " + priority + " | " + statusRu;
            if (!deadline.empty() && deadline.length() >= 10) {
                subtitle += " | " + deadline.substr(0, 10);
            }
            
            taskList.addItem(id, title, subtitle);
        }
    }
}

void TasksScreen::createTask() {
    string name = taskNameInput.getText();
    if (name.empty()) {
        messageLabel.setText("Введите название задачи");
        messageLabel.setColor(Colors::error);
        return;
    }
    
    ClientRequest req;
    req.action = "task_create";
    req.data["title"] = name;
    req.data["description"] = taskDescInput.getText();
    req.data["priority"] = priorityDropdown.getSelectedValue();
    req.data["status"] = statusDropdown.getSelectedValue();
    req.data["deadline"] = deadlinePicker.getDateTime();
    
    ClientResponse resp = clientPtr->sendRequest(req);
    
    if (resp.success) {
        messageLabel.setText("Задача ИБ создана");
        messageLabel.setColor(Colors::success);
        hideTaskForm();
        loadTasks();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}

void TasksScreen::updateTask() {
    string name = taskNameInput.getText();
    if (name.empty()) {
        messageLabel.setText("Введите название задачи");
        messageLabel.setColor(Colors::error);
        return;
    }
    
    ClientRequest req;
    req.action = "task_update";
    req.data["task_id"] = editTaskId;
    req.data["title"] = name;
    req.data["description"] = taskDescInput.getText();
    req.data["priority"] = priorityDropdown.getSelectedValue();
    req.data["status"] = statusDropdown.getSelectedValue();
    req.data["deadline"] = deadlinePicker.getDateTime();
    
    ClientResponse resp = clientPtr->sendRequest(req);
    
    if (resp.success) {
        messageLabel.setText("Задача обновлена");
        messageLabel.setColor(Colors::success);
        hideTaskForm();
        loadTasks();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}

void TasksScreen::deleteTask() {
    string selectedId = taskList.getSelectedId();
    if (selectedId.empty()) {
        messageLabel.setText("Выберите задачу");
        messageLabel.setColor(Colors::error);
        return;
    }
    
    ClientRequest req;
    req.action = "task_delete";
    req.data["task_id"] = selectedId;
    
    ClientResponse resp = clientPtr->sendRequest(req);
    
    if (resp.success) {
        messageLabel.setText("Задача удалена");
        messageLabel.setColor(Colors::success);
        showDetails = false;
        currentDetailId.clear();
        loadTasks();
    } else {
        messageLabel.setText(resp.message);
        messageLabel.setColor(Colors::error);
    }
}

void TasksScreen::showTaskForm(bool isEdit) {
    showForm = true;
    editMode = isEdit;
    collapseAllDropdowns();
    
    if (isEdit) {
        formTitleLabel.setText("Редактирование задачи ИБ");
    } else {
        formTitleLabel.setText("Новая задача ИБ");
        taskNameInput.clear();
        taskDescInput.clear();
        categoryDropdown.setSelectedIndex(0);
        priorityDropdown.setSelectedIndex(1);
        statusDropdown.setSelectedIndex(0);
    }
}

void TasksScreen::hideTaskForm() {
    showForm = false;
    editMode = false;
    editTaskId.clear();
    taskNameInput.setFocused(false);
    taskDescInput.setFocused(false);
    collapseAllDropdowns();
}

ScreenType TasksScreen::getNextScreen() const {
    return nextScreen;
}

bool TasksScreen::shouldChangeScreen() const {
    return changeScreen;
}

void TasksScreen::resetScreenChange() {
    changeScreen = false;
    showForm = false;
    editMode = false;
    showDetails = false;
    currentDetailId.clear();
    messageLabel.setText("");
    loadTasks();
    refreshClock.restart();
}
