#ifndef UI_COMPONENTS_H
#define UI_COMPONENTS_H
#include <SFML/Graphics.hpp>
#include <string>
#include <functional>
using namespace std;
class Button {
public:
    Button();
    void create(float x, float y, float width, float height, const string& text, sf::Font& font);
    void draw(sf::RenderWindow& window);
    bool isClicked(sf::Vector2i mousePos, bool mousePressed);
    bool isHovered(sf::Vector2i mousePos);
    void setEnabled(bool enabled);
    void setText(const string& text);
private:
    sf::RectangleShape shape;
    sf::RectangleShape shadowShape;
    sf::Text label;
    bool enabled;
    bool hovered;
    bool wasPressed;
};
class TextInput {
public:
    TextInput();
    void create(float x, float y, float width, float height, const string& placeholder, sf::Font& font, bool isPassword = false);
    void draw(sf::RenderWindow& window);
    void handleEvent(const sf::Event& event);
    void setFocused(bool focused);
    bool isFocused() const;
    bool containsPoint(sf::Vector2i point);
    string getText() const;
    void setText(const string& text);
    void clear();
private:
    sf::RectangleShape shape;
    sf::RectangleShape cursor;
    sf::Text displayText;
    sf::Text placeholderText;
    string text;
    string placeholder;
    bool focused;
    bool password;
    sf::Clock cursorClock;
    bool cursorVisible;
    float inputWidth;
    float textOffset;
    sf::Font* fontPtr;
    void updateDisplayText();
};
class Label {
public:
    Label();
    void create(float x, float y, const string& text, sf::Font& font, unsigned int size = 18);
    void draw(sf::RenderWindow& window);
    void setText(const string& text);
    void setColor(sf::Color color);
    void setPosition(float x, float y);
    sf::FloatRect getBounds() const;
private:
    sf::Text label;
};
class Panel {
public:
    Panel();
    void create(float x, float y, float width, float height);
    void draw(sf::RenderWindow& window);
private:
    sf::RectangleShape shape;
    sf::RectangleShape shadowShape;
};
class ListView {
public:
    ListView();
    void create(float x, float y, float width, float height, sf::Font& font);
    void draw(sf::RenderWindow& window);
    void addItem(const string& id, const string& title, const string& subtitle);
    void clearItems();
    int getSelectedIndex() const;
    string getSelectedId() const;
    void handleClick(sf::Vector2i mousePos);
    void handleScroll(float delta);
    bool containsPoint(sf::Vector2i point);
private:
    sf::RectangleShape background;
    sf::Font* fontPtr;
    float posX, posY, listWidth, listHeight;
    float scrollOffset;
    int selectedIndex;
    struct ListItem {
        string id;
        string title;
        string subtitle;
    };
    vector<ListItem> items;
};
class Dropdown {
public:
    Dropdown();
    void create(float x, float y, float width, float height, sf::Font& font);
    void draw(sf::RenderWindow& window);
    void drawBase(sf::RenderWindow& window);
    void drawExpanded(sf::RenderWindow& window);
    void addOption(const string& value, const string& displayText);
    void clearOptions();
    void setSelectedIndex(int index);
    int getSelectedIndex() const;
    string getSelectedValue() const;
    string getSelectedText() const;
    void handleClick(sf::Vector2i mousePos);
    void handleScroll(float delta);
    void handleMouseMove(sf::Vector2i mousePos);
    void handleMouseRelease();
    bool containsPoint(sf::Vector2i point);
    bool isExpanded() const;
    bool isDraggingScrollbar() const;
    bool wasRecentlyDragging() const;
    void clearDragFlag();
    void collapse();
private:
    sf::RectangleShape mainShape;
    sf::RectangleShape arrowShape;
    sf::RectangleShape dropdownBg;
    sf::Text selectedText;
    sf::Font* fontPtr;
    float posX, posY, dropWidth, dropHeight;
    bool expanded;
    int selectedIndex;
    float scrollOffset;
    int maxVisibleOptions;
    bool draggingScrollbar;
    bool recentlyDragged;
    float dragStartY;
    float dragStartOffset;
    struct DropdownOption {
        string value;
        string displayText;
    };
    vector<DropdownOption> options;
};
class DateTimePicker {
public:
    DateTimePicker();
    void create(float x, float y, float width, sf::Font& font);
    void draw(sf::RenderWindow& window);
    void drawBase(sf::RenderWindow& window);
    void drawExpanded(sf::RenderWindow& window);
    void handleClick(sf::Vector2i mousePos);
    void handleMouseMove(sf::Vector2i mousePos);
    void handleMouseRelease();
    bool containsPoint(sf::Vector2i point);
    string getDateTime() const;
    void setDateTime(const string& dateTime);
    bool isExpanded() const;
    bool isDraggingScrollbar() const;
    bool wasRecentlyDragging() const;
    void clearDragFlag();
    void collapse();
private:
    Dropdown dayDropdown;
    Dropdown monthDropdown;
    Dropdown yearDropdown;
    Dropdown hourDropdown;
    Dropdown minuteDropdown;
    Label dateLabel;
    Label timeLabel;
    float posX, posY;
    bool expanded;
};
class TextArea {
public:
    TextArea();
    void create(float x, float y, float width, float minHeight, const string& placeholder, sf::Font& font);
    void draw(sf::RenderWindow& window);
    void handleEvent(const sf::Event& event);
    void setFocused(bool focused);
    bool isFocused() const;
    bool containsPoint(sf::Vector2i point);
    string getText() const;
    void setText(const string& text);
    void clear();
    float getHeight() const;
    float getContentHeight() const;
private:
    sf::RectangleShape shape;
    sf::RectangleShape cursor;
    sf::Text displayText;
    sf::Text placeholderText;
    string text;
    string placeholder;
    bool focused;
    sf::Clock cursorClock;
    bool cursorVisible;
    float areaWidth;
    float minHeight;
    float currentHeight;
    float posX, posY;
    sf::Font* fontPtr;
    unsigned int charSize;
    vector<string> lines;
    int cursorLine;
    int cursorCol;
    void updateLines();
    void updateCursorPosition();
    void updateHeight();
};
#endif
