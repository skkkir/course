#ifndef TASKS_SCREEN_H
#define TASKS_SCREEN_H
#include "Screen.h"
#include "UIComponents.h"
using namespace std;
class TasksScreen : public Screen {
public:
    TasksScreen();
    void init(sf::Font& font, NetworkClient& client) override;
    void handleEvent(sf::Event& event, sf::RenderWindow& window) override;
    void update(sf::RenderWindow& window) override;
    void draw(sf::RenderWindow& window) override;
    ScreenType getNextScreen() const override;
    bool shouldChangeScreen() const override;
    void resetScreenChange() override;
private:
    void loadTasks();
    void createTask();
    void updateTask();
    void deleteTask();
    void showTaskForm(bool isEdit);
    void hideTaskForm();
    void showTaskDetails(const string& taskId);
    void collapseAllDropdowns();
    sf::Font* fontPtr;
    NetworkClient* clientPtr;
    sf::RectangleShape headerBg;
    Label titleLabel;
    ListView taskList;
    Button addButton;
    Button editButton;
    Button deleteButton;
    Button backButton;
    Label messageLabel;
    Panel detailPanel;
    Label detailTitleLabel;
    Label detailDescLabel;
    Label detailCategoryLabel;
    Label detailPriorityLabel;
    Label detailStatusLabel;
    Label detailDeadlineLabel;
    Label detailCreatedLabel;
    bool showDetails;
    string currentDetailId;
    Panel formPanel;
    Label formTitleLabel;
    Label taskNameLabel;
    TextInput taskNameInput;
    Label taskDescLabel;
    TextArea taskDescInput;
    Label categoryLabel;
    Dropdown categoryDropdown;
    Label priorityLabel;
    Dropdown priorityDropdown;
    Label statusLabel;
    Dropdown statusDropdown;
    Label deadlineLabel;
    DateTimePicker deadlinePicker;
    Button saveButton;
    Button cancelButton;
    bool showForm;
    bool editMode;
    string editTaskId;
    sf::Clock refreshClock;
    float refreshInterval;
    ScreenType nextScreen;
    bool changeScreen;
};
#endif
