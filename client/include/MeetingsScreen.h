#ifndef MEETINGS_SCREEN_H
#define MEETINGS_SCREEN_H
#include "Screen.h"
#include "UIComponents.h"
using namespace std;
class MeetingsScreen : public Screen {
public:
    MeetingsScreen();
    void init(sf::Font& font, NetworkClient& client) override;
    void handleEvent(sf::Event& event, sf::RenderWindow& window) override;
    void update(sf::RenderWindow& window) override;
    void draw(sf::RenderWindow& window) override;
    ScreenType getNextScreen() const override;
    bool shouldChangeScreen() const override;
    void resetScreenChange() override;
private:
    void loadMeetings();
    void createMeeting();
    void updateMeeting();
    void deleteMeeting();
    void showMeetingForm(bool isEdit);
    void hideMeetingForm();
    void showMeetingDetails(const string& meetingId);
    void collapseAllDropdowns();
    sf::Font* fontPtr;
    NetworkClient* clientPtr;
    sf::RectangleShape headerBg;
    Label titleLabel;
    ListView meetingList;
    Button addButton;
    Button editButton;
    Button deleteButton;
    Button backButton;
    Label messageLabel;
    Panel detailPanel;
    Label detailTitleLabel;
    Label detailDescLabel;
    Label detailTypeLabel;
    Label detailStartLabel;
    Label detailEndLabel;
    Label detailLocationLabel;
    Label detailCreatedLabel;
    bool showDetails;
    string currentDetailId;
    Panel formPanel;
    Label formTitleLabel;
    Label meetingNameLabel;
    TextInput meetingNameInput;
    Label meetingDescLabel;
    TextArea meetingDescInput;
    Label meetingTypeLabel;
    Dropdown meetingTypeDropdown;
    Label startTimeLabel;
    DateTimePicker startTimePicker;
    Label endTimeLabel;
    DateTimePicker endTimePicker;
    Label locationLabel;
    Dropdown locationDropdown;
    Button saveButton;
    Button cancelButton;
    bool showForm;
    bool editMode;
    string editMeetingId;
    sf::Clock refreshClock;
    float refreshInterval;
    ScreenType nextScreen;
    bool changeScreen;
};
#endif
