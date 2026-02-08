#include "UIComponents.h"
#include "UIColors.h"
#include <algorithm>
#include <cmath>
using namespace std;
Button::Button() : enabled(true), hovered(false), wasPressed(false) {
}
void Button::create(float x, float y, float width, float height, const string& text, sf::Font& font) {
    shadowShape.setSize(sf::Vector2f(width, height));
    shadowShape.setPosition(x + 3, y + 3);
    shadowShape.setFillColor(Colors::shadow);
    shape.setSize(sf::Vector2f(width, height));
    shape.setPosition(x, y);
    shape.setFillColor(Colors::primaryBrown);
    shape.setOutlineColor(Colors::darkBrown);
    shape.setOutlineThickness(2);
    label.setFont(font);
    label.setString(sf::String::fromUtf8(text.begin(), text.end()));
    label.setCharacterSize(18);
    label.setFillColor(Colors::textLight);
    sf::FloatRect textBounds = label.getLocalBounds();
    label.setPosition(
        x + (width - textBounds.width) / 2 - textBounds.left,
        y + (height - textBounds.height) / 2 - textBounds.top
    );
}
void Button::draw(sf::RenderWindow& window) {
    window.draw(shadowShape);
    window.draw(shape);
    window.draw(label);
}
bool Button::isClicked(sf::Vector2i mousePos, bool mousePressed) {
    if (!enabled) {
        return false;
    }
    sf::FloatRect bounds = shape.getGlobalBounds();
    bool contains = bounds.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    hovered = contains;
    
    if (hovered) {
        shape.setFillColor(Colors::buttonHover);
    } else {
        shape.setFillColor(Colors::primaryBrown);
    }
    
    bool clicked = false;
    if (contains && mousePressed && !wasPressed) {
        clicked = true;
        shape.setFillColor(Colors::buttonActive);
    }

    if (mousePressed) {
        wasPressed = true;
    } else {
        wasPressed = false;
    }
    
    return clicked;
}
bool Button::isHovered(sf::Vector2i mousePos) {
    sf::FloatRect bounds = shape.getGlobalBounds();
    return bounds.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
}
void Button::setEnabled(bool e) {
    enabled = e;
    if (!enabled) {
        shape.setFillColor(Colors::lightBrown);
    } else {
        shape.setFillColor(Colors::primaryBrown);
    }
}
void Button::setText(const string& text) {
    label.setString(sf::String::fromUtf8(text.begin(), text.end()));
    sf::FloatRect textBounds = label.getLocalBounds();
    sf::FloatRect shapeBounds = shape.getGlobalBounds();
    label.setPosition(
        shapeBounds.left + (shapeBounds.width - textBounds.width) / 2 - textBounds.left,
        shapeBounds.top + (shapeBounds.height - textBounds.height) / 2 - textBounds.top
    );
}
TextInput::TextInput() : focused(false), password(false), cursorVisible(true), inputWidth(0), textOffset(0), fontPtr(nullptr) {
}
void TextInput::create(float x, float y, float width, float height, const string& ph, sf::Font& font, bool isPassword) {
    password = isPassword;
    placeholder = ph;
    inputWidth = width - 20;
    fontPtr = &font;
    textOffset = 0;
    shape.setSize(sf::Vector2f(width, height));
    shape.setPosition(x, y);
    shape.setFillColor(Colors::inputBackground);
    shape.setOutlineColor(Colors::inputBorder);
    shape.setOutlineThickness(2);
    cursor.setSize(sf::Vector2f(2, height - 10));
    cursor.setPosition(x + 10, y + 5);
    cursor.setFillColor(Colors::darkBrown);
    displayText.setFont(font);
    displayText.setCharacterSize(18);
    displayText.setFillColor(Colors::textDark);
    displayText.setPosition(x + 10, y + (height - 22) / 2);
    placeholderText.setFont(font);
    placeholderText.setString(sf::String::fromUtf8(placeholder.begin(), placeholder.end()));
    placeholderText.setCharacterSize(18);
    placeholderText.setFillColor(sf::Color(150, 140, 130));
    placeholderText.setPosition(x + 10, y + (height - 22) / 2);
}
void TextInput::updateDisplayText() {
    string displayStr;
    if (password) {
        size_t charCount = 0;
        for (size_t i = 0; i < text.length(); ) {
            unsigned char c = text[i];
            if ((c & 0x80) == 0) i += 1;
            else if ((c & 0xE0) == 0xC0) i += 2;
            else if ((c & 0xF0) == 0xE0) i += 3;
            else i += 4;
            charCount++;
        }
        displayStr = string(charCount, '*');
    } else {
        displayStr = text;
    }
    displayText.setString(sf::String::fromUtf8(displayStr.begin(), displayStr.end()));
    sf::FloatRect textBounds = displayText.getLocalBounds();
    sf::FloatRect shapeBounds = shape.getGlobalBounds();
    if (textBounds.width > inputWidth) {
        textOffset = textBounds.width - inputWidth;
    } else {
        textOffset = 0;
    }
    displayText.setPosition(shapeBounds.left + 10 - textOffset, displayText.getPosition().y);
    cursor.setPosition(shapeBounds.left + 10 + textBounds.width - textOffset, cursor.getPosition().y);
}
void TextInput::draw(sf::RenderWindow& window) {
    window.draw(shape);
    sf::FloatRect shapeBounds = shape.getGlobalBounds();
    sf::View currentView = window.getView();
    sf::View clipView;
    clipView.setCenter(shapeBounds.left + shapeBounds.width / 2, shapeBounds.top + shapeBounds.height / 2);
    clipView.setSize(shapeBounds.width - 20, shapeBounds.height);
    clipView.setViewport(sf::FloatRect(
        (shapeBounds.left + 10) / window.getSize().x,
        shapeBounds.top / window.getSize().y,
        (shapeBounds.width - 20) / window.getSize().x,
        shapeBounds.height / window.getSize().y
    ));
    if (text.empty()) {
        window.draw(placeholderText);
    } else {
        window.draw(displayText);
    }
    if (focused) {
        if (cursorClock.getElapsedTime().asMilliseconds() > 500) {
            cursorVisible = !cursorVisible;
            cursorClock.restart();
        }
        if (cursorVisible) {
            float cursorX = cursor.getPosition().x;
            if (cursorX >= shapeBounds.left + 10 && cursorX <= shapeBounds.left + shapeBounds.width - 10) {
                window.draw(cursor);
            }
        }
    }
}
void TextInput::handleEvent(const sf::Event& event) {
    if (!focused) {
        return;
    }
    if (event.type == sf::Event::TextEntered) {
        if (event.text.unicode == 8) {
            if (!text.empty()) {
                size_t pos = text.length();
                while (pos > 0) {
                    unsigned char c = text[pos - 1];
                    if ((c & 0x80) == 0 || (c & 0xC0) == 0xC0) {
                        break;
                    }
                    pos--;
                }
                if (pos > 0) {
                    pos--;
                    while (pos > 0 && (text[pos] & 0xC0) == 0x80) {
                        pos--;
                    }
                }
                text = text.substr(0, pos > 0 ? pos : 0);
                if (text.length() > 0 && (text.back() & 0xC0) == 0x80) {
                    while (!text.empty() && (text.back() & 0xC0) == 0x80) {
                        text.pop_back();
                    }
                    if (!text.empty()) {
                        text.pop_back();
                    }
                }
            }
        } else if (event.text.unicode >= 32) {
            sf::Uint32 unicode = event.text.unicode;
            if (unicode < 0x80) {
                text += static_cast<char>(unicode);
            } else if (unicode < 0x800) {
                text += static_cast<char>(0xC0 | (unicode >> 6));
                text += static_cast<char>(0x80 | (unicode & 0x3F));
            } else if (unicode < 0x10000) {
                text += static_cast<char>(0xE0 | (unicode >> 12));
                text += static_cast<char>(0x80 | ((unicode >> 6) & 0x3F));
                text += static_cast<char>(0x80 | (unicode & 0x3F));
            } else {
                text += static_cast<char>(0xF0 | (unicode >> 18));
                text += static_cast<char>(0x80 | ((unicode >> 12) & 0x3F));
                text += static_cast<char>(0x80 | ((unicode >> 6) & 0x3F));
                text += static_cast<char>(0x80 | (unicode & 0x3F));
            }
        }
        updateDisplayText();
        cursorVisible = true;
        cursorClock.restart();
    }
}
void TextInput::setFocused(bool f) {
    focused = f;
    if (focused) {
        shape.setOutlineColor(Colors::primaryBrown);
        shape.setOutlineThickness(3);
    } else {
        shape.setOutlineColor(Colors::inputBorder);
        shape.setOutlineThickness(2);
    }
}
bool TextInput::isFocused() const {
    return focused;
}
bool TextInput::containsPoint(sf::Vector2i point) {
    sf::FloatRect bounds = shape.getGlobalBounds();
    return bounds.contains(static_cast<float>(point.x), static_cast<float>(point.y));
}
string TextInput::getText() const {
    return text;
}
void TextInput::setText(const string& t) {
    text = t;
    updateDisplayText();
}
void TextInput::clear() {
    text.clear();
    textOffset = 0;
    displayText.setString("");
    sf::FloatRect shapeBounds = shape.getGlobalBounds();
    displayText.setPosition(shapeBounds.left + 10, displayText.getPosition().y);
    cursor.setPosition(shapeBounds.left + 10, cursor.getPosition().y);
}
Label::Label() {
}
void Label::create(float x, float y, const string& text, sf::Font& font, unsigned int size) {
    label.setFont(font);
    label.setString(sf::String::fromUtf8(text.begin(), text.end()));
    label.setCharacterSize(size);
    label.setFillColor(Colors::textDark);
    label.setPosition(x, y);
}
void Label::draw(sf::RenderWindow& window) {
    window.draw(label);
}
void Label::setText(const string& text) {
    label.setString(sf::String::fromUtf8(text.begin(), text.end()));
}
void Label::setColor(sf::Color color) {
    label.setFillColor(color);
}
void Label::setPosition(float x, float y) {
    label.setPosition(x, y);
}
sf::FloatRect Label::getBounds() const {
    return label.getGlobalBounds();
}
Panel::Panel() {
}
void Panel::create(float x, float y, float width, float height) {
    shadowShape.setSize(sf::Vector2f(width, height));
    shadowShape.setPosition(x + 4, y + 4);
    shadowShape.setFillColor(Colors::shadow);
    shape.setSize(sf::Vector2f(width, height));
    shape.setPosition(x, y);
    shape.setFillColor(Colors::lightBrown);
    shape.setOutlineColor(Colors::accentBrown);
    shape.setOutlineThickness(2);
}
void Panel::draw(sf::RenderWindow& window) {
    window.draw(shadowShape);
    window.draw(shape);
}
ListView::ListView() : fontPtr(nullptr), posX(0), posY(0), listWidth(0), listHeight(0), scrollOffset(0), selectedIndex(-1) {
}
void ListView::create(float x, float y, float width, float height, sf::Font& font) {
    posX = x;
    posY = y;
    listWidth = width;
    listHeight = height;
    fontPtr = &font;
    background.setSize(sf::Vector2f(width, height));
    background.setPosition(x, y);
    background.setFillColor(Colors::inputBackground);
    background.setOutlineColor(Colors::inputBorder);
    background.setOutlineThickness(2);
}
void ListView::draw(sf::RenderWindow& window) {
    window.draw(background);
    if (fontPtr == nullptr) {
        return;
    }
    float itemHeight = 60;
    float currentY = posY + 5 - scrollOffset;
    for (size_t i = 0; i < items.size(); i++) {
        if (currentY + itemHeight < posY || currentY > posY + listHeight) {
            currentY += itemHeight;
            continue;
        }
        sf::RectangleShape itemBg;
        itemBg.setSize(sf::Vector2f(listWidth - 10, itemHeight - 5));
        itemBg.setPosition(posX + 5, currentY);
        if (static_cast<int>(i) == selectedIndex) {
            itemBg.setFillColor(Colors::primaryBrown);
        } else {
            itemBg.setFillColor(Colors::lightBrown);
        }
        window.draw(itemBg);
        sf::Text titleText;
        titleText.setFont(*fontPtr);
        titleText.setString(sf::String::fromUtf8(items[i].title.begin(), items[i].title.end()));
        titleText.setCharacterSize(16);
        titleText.setFillColor(static_cast<int>(i) == selectedIndex ? Colors::textLight : Colors::textDark);
        titleText.setPosition(posX + 15, currentY + 8);
        window.draw(titleText);
        sf::Text subtitleText;
        subtitleText.setFont(*fontPtr);
        subtitleText.setString(sf::String::fromUtf8(items[i].subtitle.begin(), items[i].subtitle.end()));
        subtitleText.setCharacterSize(12);
        subtitleText.setFillColor(static_cast<int>(i) == selectedIndex ? sf::Color(220, 210, 200) : sf::Color(120, 100, 80));
        subtitleText.setPosition(posX + 15, currentY + 32);
        window.draw(subtitleText);
        currentY += itemHeight;
    }
}
void ListView::addItem(const string& id, const string& title, const string& subtitle) {
    ListItem item;
    item.id = id;
    item.title = title;
    item.subtitle = subtitle;
    items.push_back(item);
}
void ListView::clearItems() {
    items.clear();
    selectedIndex = -1;
    scrollOffset = 0;
}
int ListView::getSelectedIndex() const {
    return selectedIndex;
}
string ListView::getSelectedId() const {
    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(items.size())) {
        return items[selectedIndex].id;
    }
    return "";
}
void ListView::handleClick(sf::Vector2i mousePos) {
    if (!containsPoint(mousePos)) {
        return;
    }
    float itemHeight = 60;
    float relativeY = mousePos.y - posY + scrollOffset - 5;
    int index = static_cast<int>(relativeY / itemHeight);
    if (index >= 0 && index < static_cast<int>(items.size())) {
        selectedIndex = index;
    }
}
void ListView::handleScroll(float delta) {
    float itemHeight = 60;
    float maxScroll = max(0.0f, items.size() * itemHeight - listHeight + 10);
    scrollOffset -= delta * 30;
    scrollOffset = max(0.0f, min(scrollOffset, maxScroll));
}
bool ListView::containsPoint(sf::Vector2i point) {
    sf::FloatRect bounds = background.getGlobalBounds();
    return bounds.contains(static_cast<float>(point.x), static_cast<float>(point.y));
}
Dropdown::Dropdown() : fontPtr(nullptr), posX(0), posY(0), dropWidth(0), dropHeight(0), expanded(false), selectedIndex(0), scrollOffset(0), maxVisibleOptions(4), draggingScrollbar(false), recentlyDragged(false), dragStartY(0), dragStartOffset(0) {
}
void Dropdown::create(float x, float y, float width, float height, sf::Font& font) {
    fontPtr = &font;
    posX = x;
    posY = y;
    dropWidth = width;
    dropHeight = height;
    scrollOffset = 0;
    mainShape.setSize(sf::Vector2f(width, height));
    mainShape.setPosition(x, y);
    mainShape.setFillColor(Colors::textLight);
    mainShape.setOutlineColor(Colors::accentBrown);
    mainShape.setOutlineThickness(2);
    arrowShape.setSize(sf::Vector2f(20, height));
    arrowShape.setPosition(x + width - 25, y);
    arrowShape.setFillColor(Colors::lightBrown);
    selectedText.setFont(font);
    selectedText.setCharacterSize(14);
    selectedText.setFillColor(Colors::darkBrown);
    selectedText.setPosition(x + 8, y + (height - 18) / 2);
}
void Dropdown::drawBase(sf::RenderWindow& window) {
    window.draw(mainShape);
    window.draw(arrowShape);
    sf::Text arrow;
    arrow.setFont(*fontPtr);
    arrow.setString(expanded ? "-" : "+");
    arrow.setCharacterSize(16);
    arrow.setFillColor(Colors::darkBrown);
    arrow.setPosition(posX + dropWidth - 20, posY + (dropHeight - 20) / 2);
    window.draw(arrow);
    if (!options.empty() && selectedIndex >= 0 && selectedIndex < static_cast<int>(options.size())) {
        selectedText.setString(sf::String::fromUtf8(options[selectedIndex].displayText.begin(), options[selectedIndex].displayText.end()));
    }
    window.draw(selectedText);
}
void Dropdown::drawExpanded(sf::RenderWindow& window) {
    if (expanded && !options.empty()) {
        float optionHeight = 30;
        int visibleCount = min(maxVisibleOptions, static_cast<int>(options.size()));
        float totalHeight = visibleCount * optionHeight;
        
        // Фон выпадающего списка
        dropdownBg.setSize(sf::Vector2f(dropWidth, totalHeight));
        dropdownBg.setPosition(posX, posY + dropHeight);
        dropdownBg.setFillColor(Colors::textLight);
        dropdownBg.setOutlineColor(Colors::accentBrown);
        dropdownBg.setOutlineThickness(1);
        window.draw(dropdownBg);
        
        // Вычисляем какие элементы видны
        int startIndex = static_cast<int>(scrollOffset / optionHeight);
        if (startIndex < 0) startIndex = 0;
        if (startIndex >= static_cast<int>(options.size())) startIndex = options.size() - 1;
        
        // Рисуем видимые опции
        float scrollBarWidth = 14; // Ширина полосы прокрутки
        bool hasScrollbar = static_cast<int>(options.size()) > maxVisibleOptions;
        float textAreaWidth = hasScrollbar ? (dropWidth - scrollBarWidth - 2) : (dropWidth - 2);
        
        for (int i = 0; i < visibleCount && (startIndex + i) < static_cast<int>(options.size()); ++i) {
            int optionIndex = startIndex + i;
            float drawY = posY + dropHeight + i * optionHeight;
            
            // Фон опции
            sf::RectangleShape optionBg(sf::Vector2f(textAreaWidth, optionHeight - 2));
            optionBg.setPosition(posX + 1, drawY + 1);
            optionBg.setFillColor(optionIndex == selectedIndex ? Colors::lightBrown : Colors::textLight);
            window.draw(optionBg);
            
            // Текст опции
            sf::Text optionText;
            optionText.setFont(*fontPtr);
            optionText.setString(sf::String::fromUtf8(options[optionIndex].displayText.begin(), options[optionIndex].displayText.end()));
            optionText.setCharacterSize(13);
            optionText.setFillColor(Colors::darkBrown);
            optionText.setPosition(posX + 8, drawY + 6);
            window.draw(optionText);
        }
        
        // Полоса прокрутки если элементов больше чем видно
        if (hasScrollbar) {
            // Фон для полосы прокрутки
            sf::RectangleShape scrollBg(sf::Vector2f(scrollBarWidth, totalHeight));
            scrollBg.setPosition(posX + dropWidth - scrollBarWidth, posY + dropHeight);
            scrollBg.setFillColor(sf::Color(200, 190, 180));
            window.draw(scrollBg);
            
            float maxScroll = static_cast<float>(options.size() - maxVisibleOptions) * optionHeight;
            float scrollRatio = (maxScroll > 0) ? (scrollOffset / maxScroll) : 0;
            float scrollBarHeight = max(25.0f, totalHeight * (static_cast<float>(maxVisibleOptions) / options.size()));
            float scrollBarY = posY + dropHeight + scrollRatio * (totalHeight - scrollBarHeight);
            
            sf::RectangleShape scrollBar(sf::Vector2f(scrollBarWidth - 4, scrollBarHeight));
            scrollBar.setPosition(posX + dropWidth - scrollBarWidth + 2, scrollBarY);
            scrollBar.setFillColor(draggingScrollbar ? Colors::darkBrown : Colors::accentBrown);
            window.draw(scrollBar);
        }
    }
}
void Dropdown::draw(sf::RenderWindow& window) {
    drawBase(window);
    drawExpanded(window);
}
void Dropdown::addOption(const string& value, const string& displayText) {
    DropdownOption opt;
    opt.value = value;
    opt.displayText = displayText;
    options.push_back(opt);
}
void Dropdown::clearOptions() {
    options.clear();
    selectedIndex = 0;
}
void Dropdown::setSelectedIndex(int index) {
    if (index >= 0 && index < static_cast<int>(options.size())) {
        selectedIndex = index;
    }
}
int Dropdown::getSelectedIndex() const {
    return selectedIndex;
}
string Dropdown::getSelectedValue() const {
    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(options.size())) {
        return options[selectedIndex].value;
    }
    return "";
}
string Dropdown::getSelectedText() const {
    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(options.size())) {
        return options[selectedIndex].displayText;
    }
    return "";
}
void Dropdown::handleClick(sf::Vector2i mousePos) {
    float mx = static_cast<float>(mousePos.x);
    float my = static_cast<float>(mousePos.y);

    if (mx >= posX && mx <= posX + dropWidth && my >= posY && my <= posY + dropHeight) {
        expanded = !expanded;
        scrollOffset = 0;
        draggingScrollbar = false;
        return;
    }

    if (expanded) {
        float optionHeight = 30;
        int visibleCount = min(maxVisibleOptions, static_cast<int>(options.size()));
        float totalHeight = visibleCount * optionHeight;
        float scrollBarWidth = 14;
        
        if (static_cast<int>(options.size()) > maxVisibleOptions) {
            float scrollBarX = posX + dropWidth - scrollBarWidth;
            
            if (mx >= scrollBarX && mx <= posX + dropWidth &&
                my >= posY + dropHeight && my <= posY + dropHeight + totalHeight) {

                draggingScrollbar = true;
                dragStartY = my;
                dragStartOffset = scrollOffset;
                return;
            }
        }

        if (my >= posY + dropHeight && my <= posY + dropHeight + totalHeight &&
            mx >= posX && mx <= posX + dropWidth - scrollBarWidth) {

            int startIndex = static_cast<int>(scrollOffset / optionHeight);
            int visualIndex = static_cast<int>((my - posY - dropHeight) / optionHeight);
            int clickedIndex = startIndex + visualIndex;
            
            if (clickedIndex >= 0 && clickedIndex < static_cast<int>(options.size())) {
                selectedIndex = clickedIndex;
                expanded = false;
                scrollOffset = 0;
                draggingScrollbar = false;
            }
        }
    }
}
void Dropdown::handleScroll(float delta) {
    if (!expanded) return;
    if (static_cast<int>(options.size()) <= maxVisibleOptions) return; 
    
    float optionHeight = 30;
    float maxScroll = static_cast<float>(options.size() - maxVisibleOptions) * optionHeight;

    scrollOffset -= delta * optionHeight;

    if (scrollOffset < 0) scrollOffset = 0;
    if (scrollOffset > maxScroll) scrollOffset = maxScroll;
}

void Dropdown::handleMouseMove(sf::Vector2i mousePos) {
    if (!draggingScrollbar || !expanded) return;
    if (static_cast<int>(options.size()) <= maxVisibleOptions) return;
    
    float optionHeight = 30;
    int visibleCount = min(maxVisibleOptions, static_cast<int>(options.size()));
    float totalHeight = visibleCount * optionHeight;
    float maxScroll = static_cast<float>(options.size() - maxVisibleOptions) * optionHeight;
    
    float scrollBarHeight = max(25.0f, totalHeight * (static_cast<float>(maxVisibleOptions) / options.size()));
    float scrollableTrack = totalHeight - scrollBarHeight;
    
    float deltaY = static_cast<float>(mousePos.y) - dragStartY;

    if (scrollableTrack > 0) {
        float scrollRatio = deltaY / scrollableTrack;
        scrollOffset = dragStartOffset + scrollRatio * maxScroll;
        
        if (scrollOffset < 0) scrollOffset = 0;
        if (scrollOffset > maxScroll) scrollOffset = maxScroll;
    }
}

void Dropdown::handleMouseRelease() {
    if (draggingScrollbar) {
        recentlyDragged = true;
    }
    draggingScrollbar = false;
}

bool Dropdown::isDraggingScrollbar() const {
    return draggingScrollbar;
}

bool Dropdown::wasRecentlyDragging() const {
    return recentlyDragged;
}

void Dropdown::clearDragFlag() {
    recentlyDragged = false;
}

bool Dropdown::containsPoint(sf::Vector2i point) {
    float mx = static_cast<float>(point.x);
    float my = static_cast<float>(point.y);
    if (mx >= posX && mx <= posX + dropWidth && my >= posY && my <= posY + dropHeight) {
        return true;
    }
    if (expanded) {
        float optionHeight = 30;
        int visibleCount = min(maxVisibleOptions, static_cast<int>(options.size()));
        float totalHeight = visibleCount * optionHeight;
        if (mx >= posX && mx <= posX + dropWidth && my >= posY + dropHeight && my <= posY + dropHeight + totalHeight) {
            return true;
        }
    }
    return false;
}
bool Dropdown::isExpanded() const {
    return expanded;
}
void Dropdown::collapse() {
    expanded = false;
}
DateTimePicker::DateTimePicker() : posX(0), posY(0), expanded(false) {
}
void DateTimePicker::create(float x, float y, float width, sf::Font& font) {
    posX = x;
    posY = y;
    float dropW = (width - 40) / 5;
    dayDropdown.create(x, y, dropW, 35, font);
    monthDropdown.create(x + dropW + 5, y, dropW + 15, 35, font);
    yearDropdown.create(x + 2 * dropW + 25, y, dropW + 10, 35, font);
    hourDropdown.create(x + 3 * dropW + 40, y, dropW - 10, 35, font);
    minuteDropdown.create(x + 4 * dropW + 35, y, dropW - 10, 35, font);
    for (int i = 1; i <= 31; ++i) {
        string day = (i < 10 ? "0" : "") + to_string(i);
        dayDropdown.addOption(day, day);
    }
    const char* months[] = {"Янв", "Фев", "Мар", "Апр", "Май", "Июн", "Июл", "Авг", "Сен", "Окт", "Ноя", "Дек"};
    for (int i = 0; i < 12; ++i) {
        string num = (i + 1 < 10 ? "0" : "") + to_string(i + 1);
        monthDropdown.addOption(num, months[i]);
    }
    for (int i = 2026; i <= 2030; ++i) {
        yearDropdown.addOption(to_string(i), to_string(i));
    }
    for (int i = 0; i <= 23; ++i) {
        string hour = (i < 10 ? "0" : "") + to_string(i);
        hourDropdown.addOption(hour, hour);
    }
    for (int i = 0; i <= 55; i += 5) {
        string min = (i < 10 ? "0" : "") + to_string(i);
        minuteDropdown.addOption(min, min);
    }
    dayDropdown.setSelectedIndex(24);  
    monthDropdown.setSelectedIndex(0); 
    hourDropdown.setSelectedIndex(10); 
    minuteDropdown.setSelectedIndex(0);
}
void DateTimePicker::drawBase(sf::RenderWindow& window) {
    dayDropdown.drawBase(window);
    monthDropdown.drawBase(window);
    yearDropdown.drawBase(window);
    hourDropdown.drawBase(window);
    minuteDropdown.drawBase(window);
}
void DateTimePicker::drawExpanded(sf::RenderWindow& window) {
    dayDropdown.drawExpanded(window);
    monthDropdown.drawExpanded(window);
    yearDropdown.drawExpanded(window);
    hourDropdown.drawExpanded(window);
    minuteDropdown.drawExpanded(window);
}
void DateTimePicker::draw(sf::RenderWindow& window) {
    drawBase(window);
    drawExpanded(window);
}
void DateTimePicker::handleClick(sf::Vector2i mousePos) {
    if (dayDropdown.containsPoint(mousePos)) {
        monthDropdown.collapse();
        yearDropdown.collapse();
        hourDropdown.collapse();
        minuteDropdown.collapse();
        dayDropdown.handleClick(mousePos);
    } else if (monthDropdown.containsPoint(mousePos)) {
        dayDropdown.collapse();
        yearDropdown.collapse();
        hourDropdown.collapse();
        minuteDropdown.collapse();
        monthDropdown.handleClick(mousePos);
    } else if (yearDropdown.containsPoint(mousePos)) {
        dayDropdown.collapse();
        monthDropdown.collapse();
        hourDropdown.collapse();
        minuteDropdown.collapse();
        yearDropdown.handleClick(mousePos);
    } else if (hourDropdown.containsPoint(mousePos)) {
        dayDropdown.collapse();
        monthDropdown.collapse();
        yearDropdown.collapse();
        minuteDropdown.collapse();
        hourDropdown.handleClick(mousePos);
    } else if (minuteDropdown.containsPoint(mousePos)) {
        dayDropdown.collapse();
        monthDropdown.collapse();
        yearDropdown.collapse();
        hourDropdown.collapse();
        minuteDropdown.handleClick(mousePos);
    }
}
bool DateTimePicker::containsPoint(sf::Vector2i point) {
    return dayDropdown.containsPoint(point) || 
           monthDropdown.containsPoint(point) || 
           yearDropdown.containsPoint(point) ||
           hourDropdown.containsPoint(point) || 
           minuteDropdown.containsPoint(point);
}
string DateTimePicker::getDateTime() const {
    string year = yearDropdown.getSelectedValue();
    string month = monthDropdown.getSelectedValue();
    string day = dayDropdown.getSelectedValue();
    string hour = hourDropdown.getSelectedValue();
    string minute = minuteDropdown.getSelectedValue();
    return year + "-" + month + "-" + day + " " + hour + ":" + minute;
}
void DateTimePicker::setDateTime(const string& dateTime) {
    if (dateTime.length() >= 16) {
        string year = dateTime.substr(0, 4);
        string month = dateTime.substr(5, 2);
        string day = dateTime.substr(8, 2);
        string hour = dateTime.substr(11, 2);
        string minute = dateTime.substr(14, 2);
        int dayIdx = stoi(day) - 1;
        int monthIdx = stoi(month) - 1;
        int yearIdx = stoi(year) - 2026;
        int hourIdx = stoi(hour);
        int minIdx = stoi(minute) / 5;
        if (dayIdx >= 0 && dayIdx < 31) dayDropdown.setSelectedIndex(dayIdx);
        if (monthIdx >= 0 && monthIdx < 12) monthDropdown.setSelectedIndex(monthIdx);
        if (yearIdx >= 0 && yearIdx < 5) yearDropdown.setSelectedIndex(yearIdx);
        if (hourIdx >= 0 && hourIdx < 24) hourDropdown.setSelectedIndex(hourIdx);
        if (minIdx >= 0 && minIdx < 12) minuteDropdown.setSelectedIndex(minIdx);
    }
}
bool DateTimePicker::isExpanded() const {
    return dayDropdown.isExpanded() || monthDropdown.isExpanded() || 
           yearDropdown.isExpanded() || hourDropdown.isExpanded() || 
           minuteDropdown.isExpanded();
}
void DateTimePicker::collapse() {
    dayDropdown.collapse();
    monthDropdown.collapse();
    yearDropdown.collapse();
    hourDropdown.collapse();
    minuteDropdown.collapse();
}
void DateTimePicker::handleMouseMove(sf::Vector2i mousePos) {
    dayDropdown.handleMouseMove(mousePos);
    monthDropdown.handleMouseMove(mousePos);
    yearDropdown.handleMouseMove(mousePos);
    hourDropdown.handleMouseMove(mousePos);
    minuteDropdown.handleMouseMove(mousePos);
}
void DateTimePicker::handleMouseRelease() {
    dayDropdown.handleMouseRelease();
    monthDropdown.handleMouseRelease();
    yearDropdown.handleMouseRelease();
    hourDropdown.handleMouseRelease();
    minuteDropdown.handleMouseRelease();
}
bool DateTimePicker::isDraggingScrollbar() const {
    return dayDropdown.isDraggingScrollbar() || monthDropdown.isDraggingScrollbar() ||
           yearDropdown.isDraggingScrollbar() || hourDropdown.isDraggingScrollbar() ||
           minuteDropdown.isDraggingScrollbar();
}
bool DateTimePicker::wasRecentlyDragging() const {
    return dayDropdown.wasRecentlyDragging() || monthDropdown.wasRecentlyDragging() ||
           yearDropdown.wasRecentlyDragging() || hourDropdown.wasRecentlyDragging() ||
           minuteDropdown.wasRecentlyDragging();
}
void DateTimePicker::clearDragFlag() {
    dayDropdown.clearDragFlag();
    monthDropdown.clearDragFlag();
    yearDropdown.clearDragFlag();
    hourDropdown.clearDragFlag();
    minuteDropdown.clearDragFlag();
}
TextArea::TextArea() : focused(false), cursorVisible(true), areaWidth(0), minHeight(0), 
    currentHeight(0), posX(0), posY(0), fontPtr(nullptr), charSize(14), cursorLine(0), cursorCol(0) {
}
void TextArea::create(float x, float y, float width, float height, const string& ph, sf::Font& font) {
    posX = x;
    posY = y;
    areaWidth = width;
    minHeight = height;
    currentHeight = height;
    placeholder = ph;
    fontPtr = &font;
    shape.setSize(sf::Vector2f(width, height));
    shape.setPosition(x, y);
    shape.setFillColor(Colors::inputBackground);
    shape.setOutlineColor(Colors::inputBorder);
    shape.setOutlineThickness(2);
    cursor.setSize(sf::Vector2f(2, charSize + 4));
    cursor.setPosition(x + 5, y + 5);
    cursor.setFillColor(Colors::darkBrown);
    displayText.setFont(font);
    displayText.setCharacterSize(charSize);
    displayText.setFillColor(Colors::textDark);
    displayText.setPosition(x + 5, y + 5);
    placeholderText.setFont(font);
    placeholderText.setString(sf::String::fromUtf8(placeholder.begin(), placeholder.end()));
    placeholderText.setCharacterSize(charSize);
    placeholderText.setFillColor(sf::Color(150, 140, 130));
    placeholderText.setPosition(x + 5, y + 5);
    lines.push_back("");
}
void TextArea::updateHeight() {
    float lineHeight = charSize + 6;
    float contentHeight = lines.size() * lineHeight + 10;
    currentHeight = max(minHeight, contentHeight);
    shape.setSize(sf::Vector2f(areaWidth, currentHeight));
}
void TextArea::updateLines() {
    lines.clear();
    string currentLine;
    sf::Text testText;
    testText.setFont(*fontPtr);
    testText.setCharacterSize(charSize);
    float maxWidth = areaWidth - 15;
    size_t i = 0;
    while (i < text.length()) {
        unsigned char c = text[i];
        size_t charLen = 1;
        if ((c & 0x80) == 0) charLen = 1;
        else if ((c & 0xE0) == 0xC0) charLen = 2;
        else if ((c & 0xF0) == 0xE0) charLen = 3;
        else charLen = 4;
        string ch = text.substr(i, charLen);
        if (ch == "\n") {
            lines.push_back(currentLine);
            currentLine.clear();
            i += charLen;
            continue;
        }
        string testLine = currentLine + ch;
        testText.setString(sf::String::fromUtf8(testLine.begin(), testLine.end()));
        if (testText.getLocalBounds().width > maxWidth && !currentLine.empty()) {
            lines.push_back(currentLine);
            currentLine = ch;
        } else {
            currentLine += ch;
        }
        i += charLen;
    }
    lines.push_back(currentLine);
    updateHeight();
}
void TextArea::updateCursorPosition() {
    float lineHeight = charSize + 6;
    float cursorY = posY + 5 + cursorLine * lineHeight;
    sf::Text lineText;
    lineText.setFont(*fontPtr);
    lineText.setCharacterSize(charSize);
    if (cursorLine < static_cast<int>(lines.size())) {
        string lineUpToCursor;
        size_t col = 0;
        size_t i = 0;
        while (i < lines[cursorLine].length() && col < static_cast<size_t>(cursorCol)) {
            unsigned char c = lines[cursorLine][i];
            size_t charLen = 1;
            if ((c & 0x80) == 0) charLen = 1;
            else if ((c & 0xE0) == 0xC0) charLen = 2;
            else if ((c & 0xF0) == 0xE0) charLen = 3;
            else charLen = 4;
            lineUpToCursor += lines[cursorLine].substr(i, charLen);
            i += charLen;
            col++;
        }
        lineText.setString(sf::String::fromUtf8(lineUpToCursor.begin(), lineUpToCursor.end()));
        float cursorX = posX + 5 + lineText.getLocalBounds().width;
        cursor.setPosition(cursorX, cursorY);
    } else {
        cursor.setPosition(posX + 5, cursorY);
    }
}
void TextArea::draw(sf::RenderWindow& window) {
    window.draw(shape);
    if (text.empty()) {
        window.draw(placeholderText);
    } else {
        float lineHeight = charSize + 6;
        float currentY = posY + 5;
        for (size_t i = 0; i < lines.size(); ++i) {
            sf::Text lineText;
            lineText.setFont(*fontPtr);
            lineText.setCharacterSize(charSize);
            lineText.setFillColor(Colors::textDark);
            lineText.setString(sf::String::fromUtf8(lines[i].begin(), lines[i].end()));
            lineText.setPosition(posX + 5, currentY);
            window.draw(lineText);
            currentY += lineHeight;
        }
    }
    if (focused) {
        if (cursorClock.getElapsedTime().asMilliseconds() > 500) {
            cursorVisible = !cursorVisible;
            cursorClock.restart();
        }
        if (cursorVisible) {
            window.draw(cursor);
        }
    }
}
void TextArea::handleEvent(const sf::Event& event) {
    if (!focused) return;
    if (event.type == sf::Event::TextEntered) {
        sf::Uint32 unicode = event.text.unicode;
        if (unicode == 8) {
            if (!text.empty()) {
                size_t pos = text.length();
                while (pos > 0) {
                    unsigned char c = text[pos - 1];
                    if ((c & 0x80) == 0 || (c & 0xC0) == 0xC0) break;
                    pos--;
                }
                if (pos > 0) {
                    text = text.substr(0, pos - 1);
                }
            }
        } else if (unicode == 13 || unicode == 10) {
            text += '\n';
        } else if (unicode >= 32) {
            if (unicode < 0x80) {
                text += static_cast<char>(unicode);
            } else if (unicode < 0x800) {
                text += static_cast<char>(0xC0 | (unicode >> 6));
                text += static_cast<char>(0x80 | (unicode & 0x3F));
            } else if (unicode < 0x10000) {
                text += static_cast<char>(0xE0 | (unicode >> 12));
                text += static_cast<char>(0x80 | ((unicode >> 6) & 0x3F));
                text += static_cast<char>(0x80 | (unicode & 0x3F));
            } else {
                text += static_cast<char>(0xF0 | (unicode >> 18));
                text += static_cast<char>(0x80 | ((unicode >> 12) & 0x3F));
                text += static_cast<char>(0x80 | ((unicode >> 6) & 0x3F));
                text += static_cast<char>(0x80 | (unicode & 0x3F));
            }
        }
        updateLines();
        cursorLine = static_cast<int>(lines.size()) - 1;
        size_t col = 0;
        for (size_t i = 0; i < lines[cursorLine].length(); ) {
            unsigned char c = lines[cursorLine][i];
            size_t charLen = 1;
            if ((c & 0x80) == 0) charLen = 1;
            else if ((c & 0xE0) == 0xC0) charLen = 2;
            else if ((c & 0xF0) == 0xE0) charLen = 3;
            else charLen = 4;
            i += charLen;
            col++;
        }
        cursorCol = static_cast<int>(col);
        updateCursorPosition();
        cursorVisible = true;
        cursorClock.restart();
    }
}
void TextArea::setFocused(bool f) {
    focused = f;
    if (focused) {
        shape.setOutlineColor(Colors::primaryBrown);
        shape.setOutlineThickness(3);
    } else {
        shape.setOutlineColor(Colors::inputBorder);
        shape.setOutlineThickness(2);
    }
}
bool TextArea::isFocused() const {
    return focused;
}
bool TextArea::containsPoint(sf::Vector2i point) {
    sf::FloatRect bounds = shape.getGlobalBounds();
    return bounds.contains(static_cast<float>(point.x), static_cast<float>(point.y));
}
string TextArea::getText() const {
    return text;
}
void TextArea::setText(const string& t) {
    text = t;
    updateLines();
    cursorLine = static_cast<int>(lines.size()) - 1;
    cursorCol = 0;
    updateCursorPosition();
}
void TextArea::clear() {
    text.clear();
    lines.clear();
    lines.push_back("");
    cursorLine = 0;
    cursorCol = 0;
    currentHeight = minHeight;
    shape.setSize(sf::Vector2f(areaWidth, minHeight));
    cursor.setPosition(posX + 5, posY + 5);
}
float TextArea::getHeight() const {
    return currentHeight;
}
float TextArea::getContentHeight() const {
    float lineHeight = charSize + 6;
    return lines.size() * lineHeight + 10;
}
