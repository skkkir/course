#ifndef NOTES_SCREEN_H
#define NOTES_SCREEN_H
#include "Screen.h"
#include "UIComponents.h"
using namespace std;
class NotesScreen : public Screen {
public:
    NotesScreen();
    void init(sf::Font& font, NetworkClient& client) override;
    void handleEvent(sf::Event& event, sf::RenderWindow& window) override;
    void update(sf::RenderWindow& window) override;
    void draw(sf::RenderWindow& window) override;
    ScreenType getNextScreen() const override;
    bool shouldChangeScreen() const override;
    void resetScreenChange() override;
private:
    void loadNotes();
    void createNote();
    void updateNote();
    void deleteNote();
    void showNoteForm(bool isEdit);
    void hideNoteForm();
    void showNoteDetails(const string& noteId);
    sf::Font* fontPtr;
    NetworkClient* clientPtr;
    sf::RectangleShape headerBg;
    Label titleLabel;
    ListView noteList;
    Button addButton;
    Button editButton;
    Button deleteButton;
    Button backButton;
    Label messageLabel;
    Panel detailPanel;
    Label detailTitleLabel;
    Label detailContentLabel;
    Label detailCreatedLabel;
    Label detailUpdatedLabel;
    bool showDetails;
    string currentDetailId;
    Panel formPanel;
    Label formTitleLabel;
    Label noteNameLabel;
    TextInput noteNameInput;
    Label noteContentLabel;
    TextArea noteContentInput;
    Button saveButton;
    Button cancelButton;
    bool showForm;
    bool editMode;
    string editNoteId;
    sf::Clock refreshClock;
    float refreshInterval;
    ScreenType nextScreen;
    bool changeScreen;
};
#endif
