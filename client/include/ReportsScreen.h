#ifndef REPORTS_SCREEN_H
#define REPORTS_SCREEN_H
#include "Screen.h"
#include "UIComponents.h"
using namespace std;
class ReportsScreen : public Screen {
public:
    ReportsScreen();
    void init(sf::Font& font, NetworkClient& client) override;
    void handleEvent(sf::Event& event, sf::RenderWindow& window) override;
    void update(sf::RenderWindow& window) override;
    void draw(sf::RenderWindow& window) override;
    ScreenType getNextScreen() const override;
    bool shouldChangeScreen() const override;
    void resetScreenChange() override;
private:
    void loadReports();
    void generateReport();
    void viewReport();
    void deleteReport();
    sf::Font* fontPtr;
    NetworkClient* clientPtr;
    sf::RectangleShape headerBg;
    Label titleLabel;
    ListView reportList;
    Button generateButton;
    Button viewButton;
    Button deleteButton;
    Button backButton;
    Label messageLabel;
    Panel viewPanel;
    Label viewTitleLabel;
    Label reportContentLabel;
    Button closeViewButton;
    bool showView;
    ScreenType nextScreen;
    bool changeScreen;
};
#endif
