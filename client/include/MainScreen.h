#ifndef MAIN_SCREEN_H
#define MAIN_SCREEN_H
#include "Screen.h"
#include "UIComponents.h"
#include <vector>
using namespace std;
struct MenuCard {
    sf::RectangleShape shadow;
    sf::RectangleShape background;
    sf::RectangleShape iconBg;
    sf::CircleShape iconCircle;
    sf::Text iconText;
    sf::Text titleText;
    sf::Text countText;
    sf::Color baseColor;
    sf::Color hoverColor;
    bool hovered;
    bool wasPressed;
    float scale;
    float targetScale;
    void create(float x, float y, float width, float height, const string& title, const string& icon, sf::Font& font, sf::Color base, sf::Color hover);
    void draw(sf::RenderWindow& window);
    bool isClicked(sf::Vector2i mousePos, bool mousePressed);
    void setCount(int count);
    void updateAnimation(float deltaTime);
};
struct InfoWidget {
    sf::RectangleShape background;
    sf::RectangleShape iconBg;
    sf::Text iconText;
    sf::Text titleText;
    sf::Text valueText;
    sf::Text subtitleText;
    void create(float x, float y, float width, float height, const string& icon, const string& title, sf::Font& font, sf::Color bgColor);
    void setValue(const string& value, const string& subtitle = "");
    void draw(sf::RenderWindow& window);
};
struct QuickTip {
    sf::RectangleShape background;
    sf::Text iconText;
    sf::Text tipText;
    sf::Font* fontPtr;
    int currentTipIndex;
    float tipTimer;
    vector<string> tips;
    void create(float x, float y, float width, float height, sf::Font& font);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
};
class MainScreen : public Screen {
public:
    MainScreen();
    void init(sf::Font& font, NetworkClient& client) override;
    void handleEvent(sf::Event& event, sf::RenderWindow& window) override;
    void update(sf::RenderWindow& window) override;
    void draw(sf::RenderWindow& window) override;
    ScreenType getNextScreen() const override;
    bool shouldChangeScreen() const override;
    void resetScreenChange() override;
    void setUserName(const string& name);
private:
    void loadStatistics();
    void updateWidgets();
    sf::Font* fontPtr;
    NetworkClient* clientPtr;
    sf::RectangleShape headerBg;
    sf::RectangleShape headerDecor;
    sf::Text titleText;
    sf::Text userText;
    sf::Text dateText;
    sf::Text timeText;
    MenuCard tasksCard;
    MenuCard meetingsCard;
    MenuCard notesCard;
    MenuCard reportsCard;
    sf::RectangleShape statPanel;
    sf::Text statTitle;
    InfoWidget todayTasksWidget;
    InfoWidget todayMeetingsWidget;
    InfoWidget completedWidget;
    InfoWidget productivityWidget;
    QuickTip quickTip;
    sf::RectangleShape summaryPanel;
    sf::Text summaryTitle;
    sf::Text summaryLine1;
    sf::Text summaryLine2;
    sf::Text summaryLine3;
    sf::Text summaryLine4;
    Button logoutButton;
    ScreenType nextScreen;
    bool changeScreen;
    string userName;
    int taskCount;
    int meetingCount;
    int noteCount;
    int reportCount;
    int todayTasks;
    int todayMeetings;
    int completedTasks;
    int pendingTasks;
    int overdueTasks;
    sf::Clock animClock;
    sf::Clock timeClock;
    sf::Clock refreshClock;
    float refreshInterval;
    float animationTime;
};
#endif
