#include "MainScreen.h"
#include "UIColors.h"
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cmath>
using namespace std;
void MenuCard::create(float x, float y, float width, float height, const string& title, const string& icon, sf::Font& font, sf::Color base, sf::Color hover) {
    baseColor = base;
    hoverColor = hover;
    hovered = false;
    wasPressed = false;
    scale = 1.0f;
    targetScale = 1.0f;
    shadow.setSize(sf::Vector2f(width, height));
    shadow.setPosition(x + 4, y + 4);
    shadow.setFillColor(sf::Color(0, 0, 0, 50));
    background.setSize(sf::Vector2f(width, height));
    background.setPosition(x, y);
    background.setFillColor(base);
    background.setOutlineColor(sf::Color(base.r > 30 ? base.r - 30 : 0, base.g > 30 ? base.g - 30 : 0, base.b > 30 ? base.b - 30 : 0));
    background.setOutlineThickness(2);
    float iconSize = 45;
    iconCircle.setRadius(iconSize / 2);
    iconCircle.setPosition(x + width / 2 - iconSize / 2, y + 15);
    iconCircle.setFillColor(sf::Color(255, 255, 255, 70));
    iconText.setFont(font);
    iconText.setString(sf::String::fromUtf8(icon.begin(), icon.end()));
    iconText.setCharacterSize(22);
    iconText.setFillColor(Colors::textLight);
    sf::FloatRect iconBounds = iconText.getLocalBounds();
    iconText.setPosition(x + width / 2 - iconBounds.width / 2, y + 24);
    titleText.setFont(font);
    titleText.setString(sf::String::fromUtf8(title.begin(), title.end()));
    titleText.setCharacterSize(14);
    titleText.setFillColor(Colors::textLight);
    titleText.setStyle(sf::Text::Bold);
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setPosition(x + width / 2 - titleBounds.width / 2, y + 68);
    countText.setFont(font);
    countText.setString("0");
    countText.setCharacterSize(11);
    countText.setFillColor(sf::Color(255, 255, 255, 200));
    sf::FloatRect countBounds = countText.getLocalBounds();
    countText.setPosition(x + width / 2 - countBounds.width / 2, y + 88);
}
void MenuCard::updateAnimation(float deltaTime) {
    float speed = 8.0f;
    scale += (targetScale - scale) * speed * deltaTime;
}
void MenuCard::draw(sf::RenderWindow& window) {
    sf::Vector2f center = background.getPosition() + background.getSize() / 2.0f;
    sf::Transform transform;
    transform.translate(center);
    transform.scale(scale, scale);
    transform.translate(-center);
    sf::RenderStates states;
    states.transform = transform;
    window.draw(shadow, states);
    window.draw(background, states);
    window.draw(iconCircle, states);
    window.draw(iconText, states);
    window.draw(titleText, states);
    window.draw(countText, states);
}
bool MenuCard::isClicked(sf::Vector2i mousePos, bool mousePressed) {
    sf::FloatRect bounds = background.getGlobalBounds();
    bool contains = bounds.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    if (contains) {
        background.setFillColor(hoverColor);
        targetScale = 1.05f;
    } else {
        background.setFillColor(baseColor);
        targetScale = 1.0f;
    }
    if (contains && mousePressed && !wasPressed) {
        wasPressed = true;
        return true;
    }
    if (!mousePressed) {
        wasPressed = false;
    }
    return false;
}
void MenuCard::setCount(int count) {
    string text = to_string(count) + " ";
    if (count % 10 == 1 && count % 100 != 11) {
        text += "элемент";
    } else if (count % 10 >= 2 && count % 10 <= 4 && (count % 100 < 10 || count % 100 >= 20)) {
        text += "элемента";
    } else {
        text += "элементов";
    }
    countText.setString(sf::String::fromUtf8(text.begin(), text.end()));
    sf::FloatRect bounds = countText.getLocalBounds();
    sf::FloatRect bgBounds = background.getGlobalBounds();
    countText.setPosition(bgBounds.left + bgBounds.width / 2 - bounds.width / 2, bgBounds.top + 88);
}
void InfoWidget::create(float x, float y, float width, float height, const string& icon, const string& title, sf::Font& font, sf::Color bgColor) {
    background.setSize(sf::Vector2f(width, height));
    background.setPosition(x, y);
    background.setFillColor(bgColor);
    background.setOutlineColor(sf::Color(bgColor.r > 20 ? bgColor.r - 20 : 0, bgColor.g > 20 ? bgColor.g - 20 : 0, bgColor.b > 20 ? bgColor.b - 20 : 0));
    background.setOutlineThickness(1);
    iconBg.setSize(sf::Vector2f(36, 36));
    iconBg.setPosition(x + 10, y + (height - 36) / 2);
    iconBg.setFillColor(sf::Color(255, 255, 255, 40));
    iconText.setFont(font);
    iconText.setString(sf::String::fromUtf8(icon.begin(), icon.end()));
    iconText.setCharacterSize(18);
    iconText.setFillColor(Colors::textLight);
    sf::FloatRect ib = iconText.getLocalBounds();
    iconText.setPosition(x + 10 + 18 - ib.width / 2, y + (height - 36) / 2 + 8);
    titleText.setFont(font);
    titleText.setString(sf::String::fromUtf8(title.begin(), title.end()));
    titleText.setCharacterSize(11);
    titleText.setFillColor(sf::Color(255, 255, 255, 180));
    titleText.setPosition(x + 55, y + 8);
    valueText.setFont(font);
    valueText.setString("0");
    valueText.setCharacterSize(22);
    valueText.setFillColor(Colors::textLight);
    valueText.setStyle(sf::Text::Bold);
    valueText.setPosition(x + 55, y + 22);
    subtitleText.setFont(font);
    subtitleText.setString("");
    subtitleText.setCharacterSize(10);
    subtitleText.setFillColor(sf::Color(255, 255, 255, 150));
    subtitleText.setPosition(x + 55, y + 50);
}
void InfoWidget::setValue(const string& value, const string& subtitle) {
    valueText.setString(sf::String::fromUtf8(value.begin(), value.end()));
    subtitleText.setString(sf::String::fromUtf8(subtitle.begin(), subtitle.end()));
}
void InfoWidget::draw(sf::RenderWindow& window) {
    window.draw(background);
    window.draw(iconBg);
    window.draw(iconText);
    window.draw(titleText);
    window.draw(valueText);
    window.draw(subtitleText);
}
void QuickTip::create(float x, float y, float width, float height, sf::Font& font) {
    fontPtr = &font;
    currentTipIndex = 0;
    tipTimer = 0;
    background.setSize(sf::Vector2f(width, height));
    background.setPosition(x, y);
    background.setFillColor(sf::Color(255, 255, 255, 40));
    background.setOutlineColor(Colors::accentBrown);
    background.setOutlineThickness(1);
    iconText.setFont(font);
    string bulb = "!";
    iconText.setString(sf::String::fromUtf8(bulb.begin(), bulb.end()));
    iconText.setCharacterSize(18);
    iconText.setFillColor(Colors::accent);
    iconText.setStyle(sf::Text::Bold);
    iconText.setPosition(x + 15, y + 12);
    tipText.setFont(font);
    tipText.setCharacterSize(12);
    tipText.setFillColor(Colors::darkBrown);
    tipText.setPosition(x + 40, y + 14);
    tips.push_back("Проверяйте SIEM-оповещения каждое утро");
    tips.push_back("Делегируйте, что можно");
    tips.push_back("Приоритет: критические уязвимости > срочные задачи");
    tips.push_back("Документируйте все инциденты ИБ");
    tips.push_back("Регулярно обновляйте модель угроз");
    tips.push_back("Планируйте аудиты безопасности заранее");
    tips.push_back("Фиксируйте риски в заметках сразу");
    tips.push_back("Проводите security awareness раз в месяц");
    tips.push_back("Резервное копирование — критически важно!");
    tips.push_back("Контролируйте сроки сертификатов и лицензий");
}
void QuickTip::update(float deltaTime) {
    tipTimer += deltaTime;
    if (tipTimer > 5.0f) {
        tipTimer = 0;
        currentTipIndex = (currentTipIndex + 1) % tips.size();
        string tip = tips[currentTipIndex];
        tipText.setString(sf::String::fromUtf8(tip.begin(), tip.end()));
    }
}
void QuickTip::draw(sf::RenderWindow& window) {
    window.draw(background);
    window.draw(iconText);
    window.draw(tipText);
}
MainScreen::MainScreen() : fontPtr(nullptr), clientPtr(nullptr), nextScreen(ScreenType::Main), changeScreen(false),
    taskCount(0), meetingCount(0), noteCount(0), reportCount(0), todayTasks(0), todayMeetings(0),
    completedTasks(0), pendingTasks(0), overdueTasks(0), refreshInterval(3.0f), animationTime(0) {
}
void MainScreen::init(sf::Font& font, NetworkClient& client) {
    fontPtr = &font;
    clientPtr = &client;
    headerBg.setSize(sf::Vector2f(800, 65));
    headerBg.setPosition(0, 0);
    headerBg.setFillColor(Colors::darkBrown);
    headerDecor.setSize(sf::Vector2f(800, 3));
    headerDecor.setPosition(0, 65);
    headerDecor.setFillColor(Colors::accent);
    string titleStr = "Тайм-менеджмент ИБ";
    titleText.setFont(font);
    titleText.setString(sf::String::fromUtf8(titleStr.begin(), titleStr.end()));
    titleText.setCharacterSize(20);
    titleText.setFillColor(Colors::textLight);
    titleText.setStyle(sf::Text::Bold);
    titleText.setPosition(25, 10);
    userText.setFont(font);
    userText.setCharacterSize(12);
    userText.setFillColor(sf::Color(255, 255, 255, 200));
    userText.setPosition(25, 38);
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);
    stringstream dateStr;
    const char* months[] = {"января", "февраля", "марта", "апреля", "мая", "июня", 
                            "июля", "августа", "сентября", "октября", "ноября", "декабря"};
    const char* weekdays[] = {"Вс", "Пн", "Вт", "Ср", "Чт", "Пт", "Сб"};
    dateStr << weekdays[ltm->tm_wday] << ", " << ltm->tm_mday << " " << months[ltm->tm_mon];
    string dateString = dateStr.str();
    dateText.setFont(font);
    dateText.setString(sf::String::fromUtf8(dateString.begin(), dateString.end()));
    dateText.setCharacterSize(12);
    dateText.setFillColor(sf::Color(255, 255, 255, 200));
    sf::FloatRect dateBounds = dateText.getLocalBounds();
    dateText.setPosition(800 - dateBounds.width - 25, 15);
    stringstream timeStr;
    timeStr << setfill('0') << setw(2) << ltm->tm_hour << ":" << setw(2) << ltm->tm_min << ":" << setw(2) << ltm->tm_sec;
    string timeString = timeStr.str();
    timeText.setFont(font);
    timeText.setString(timeString);
    timeText.setCharacterSize(16);
    timeText.setFillColor(Colors::textLight);
    timeText.setStyle(sf::Text::Bold);
    sf::FloatRect timeBounds = timeText.getLocalBounds();
    timeText.setPosition(800 - timeBounds.width - 25, 36);
    float cardWidth = 150;
    float cardHeight = 110;
    float totalWidth = cardWidth * 4 + 12 * 3;
    float startX = (800 - totalWidth) / 2;
    float startY = 82;
    float gap = 12;
    tasksCard.create(startX, startY, cardWidth, cardHeight, "ЗАДАЧИ ИБ", "T", font, Colors::cardTasks, Colors::cardTasksHover);
    meetingsCard.create(startX + cardWidth + gap, startY, cardWidth, cardHeight, "СОВЕЩАНИЯ", "B", font, Colors::cardMeetings, Colors::cardMeetingsHover);
    notesCard.create(startX + (cardWidth + gap) * 2, startY, cardWidth, cardHeight, "ИНЦИДЕНТЫ", "!", font, Colors::cardNotes, Colors::cardNotesHover);
    reportsCard.create(startX + (cardWidth + gap) * 3, startY, cardWidth, cardHeight, "ОТЧЁТЫ ИБ", "O", font, Colors::cardReports, Colors::cardReportsHover);
    statPanel.setSize(sf::Vector2f(760, 380));
    statPanel.setPosition(20, 205);
    statPanel.setFillColor(Colors::statCard);
    statPanel.setOutlineColor(Colors::statCardBorder);
    statPanel.setOutlineThickness(2);
    string statTitleStr = "Дашборд безопасности";
    statTitle.setFont(font);
    statTitle.setString(sf::String::fromUtf8(statTitleStr.begin(), statTitleStr.end()));
    statTitle.setCharacterSize(16);
    statTitle.setFillColor(Colors::darkBrown);
    statTitle.setStyle(sf::Text::Bold);
    statTitle.setPosition(40, 218);
    float widgetW = 170;
    float widgetH = 70;
    float widgetGap = 10;
    float widgetStartX = 40;
    float widgetStartY = 250;
    todayTasksWidget.create(widgetStartX, widgetStartY, widgetW, widgetH, "T", "Задачи ИБ сегодня", font, Colors::cardTasks);
    todayMeetingsWidget.create(widgetStartX + widgetW + widgetGap, widgetStartY, widgetW, widgetH, "B", "Совещания сегодня", font, Colors::cardMeetings);
    completedWidget.create(widgetStartX + (widgetW + widgetGap) * 2, widgetStartY, widgetW, widgetH, "+", "Закрыто задач", font, Colors::success);
    productivityWidget.create(widgetStartX + (widgetW + widgetGap) * 3, widgetStartY, widgetW, widgetH, "%", "Эффективность", font, Colors::accentBrown);
    quickTip.create(40, 335, 720, 45, font);
    summaryPanel.setSize(sf::Vector2f(720, 190));
    summaryPanel.setPosition(40, 395);
    summaryPanel.setFillColor(sf::Color(255, 255, 255, 60));
    summaryPanel.setOutlineColor(sf::Color(150, 120, 90, 100));
    summaryPanel.setOutlineThickness(1);
    string summaryTitleStr = "Общая статистика ИБ-руководителя";
    summaryTitle.setFont(font);
    summaryTitle.setString(sf::String::fromUtf8(summaryTitleStr.begin(), summaryTitleStr.end()));
    summaryTitle.setCharacterSize(14);
    summaryTitle.setFillColor(Colors::darkBrown);
    summaryTitle.setStyle(sf::Text::Bold);
    summaryTitle.setPosition(55, 408);
    summaryLine1.setFont(font);
    summaryLine1.setCharacterSize(13);
    summaryLine1.setFillColor(Colors::textDark);
    summaryLine1.setPosition(55, 440);
    summaryLine2.setFont(font);
    summaryLine2.setCharacterSize(13);
    summaryLine2.setFillColor(Colors::textDark);
    summaryLine2.setPosition(55, 470);
    summaryLine3.setFont(font);
    summaryLine3.setCharacterSize(13);
    summaryLine3.setFillColor(Colors::textDark);
    summaryLine3.setPosition(55, 500);
    summaryLine4.setFont(font);
    summaryLine4.setCharacterSize(13);
    summaryLine4.setFillColor(Colors::textDark);
    summaryLine4.setPosition(55, 530);
    logoutButton.create(660, 555, 110, 35, "Выход", font);
}
void MainScreen::updateWidgets() {
    todayTasksWidget.setValue(to_string(todayTasks), pendingTasks > 0 ? "в работе: " + to_string(pendingTasks) : "");
    todayMeetingsWidget.setValue(to_string(todayMeetings), meetingCount > 0 ? "всего: " + to_string(meetingCount) : "");
    completedWidget.setValue(to_string(completedTasks), taskCount > 0 ? "из " + to_string(taskCount) + " задач" : "");
    int productivity = taskCount > 0 ? (completedTasks * 100 / taskCount) : 0;
    productivityWidget.setValue(to_string(productivity) + "%", productivity >= 70 ? "отлично!" : (productivity >= 40 ? "хорошо" : "можно лучше"));
    string line1 = "• Задачи ИБ: " + to_string(taskCount) + "  |  Закрыто: " + to_string(completedTasks) + "  |  В работе: " + to_string(pendingTasks) + "  |  Просрочено: " + to_string(overdueTasks);
    summaryLine1.setString(sf::String::fromUtf8(line1.begin(), line1.end()));
    string line2 = "• Совещания по ИБ: " + to_string(meetingCount) + "  |  Запланировано на сегодня: " + to_string(todayMeetings);
    summaryLine2.setString(sf::String::fromUtf8(line2.begin(), line2.end()));
    string line3 = "• Записей/инцидентов: " + to_string(noteCount) + "  |  Отчётов по ИБ: " + to_string(reportCount);
    summaryLine3.setString(sf::String::fromUtf8(line3.begin(), line3.end()));
    string advice;
    if (overdueTasks > 0) {
        advice = "⚠ ВНИМАНИЕ: Просроченные задачи ИБ требуют немедленного внимания!";
    } else if (todayTasks == 0 && todayMeetings == 0) {
        advice = "✓ Свободный день — время для анализа рисков и планирования аудитов";
    } else if (productivity >= 70) {
        advice = "✓ Отличный контроль задач ИБ! Уровень защищённости растёт.";
    } else {
        advice = "→ Рекомендация: Начните с критических задач безопасности";
    }
    summaryLine4.setString(sf::String::fromUtf8(advice.begin(), advice.end()));
}
void MainScreen::loadStatistics() {
    ClientRequest req;
    req.action = "task_list";
    ClientResponse resp = clientPtr->sendRequest(req);
    if (resp.success) {
        taskCount = 0;
        todayTasks = 0;
        completedTasks = 0;
        pendingTasks = 0;
        overdueTasks = 0;
        time_t now = time(nullptr);
        tm* ltm = localtime(&now);
        stringstream todayStr;
        todayStr << (1900 + ltm->tm_year) << "-" << setfill('0') << setw(2) << (ltm->tm_mon + 1) << "-" << setw(2) << ltm->tm_mday;
        string today = todayStr.str();
        for (const auto& task : resp.dataList) {
            taskCount++;
            string status = task.count("status") ? task.at("status") : "pending";
            if (status == "completed" || status == "done") {
                completedTasks++;
            } else if (status == "overdue") {
                overdueTasks++;
            } else {
                pendingTasks++;
            }
            string deadline = task.count("deadline") ? task.at("deadline") : "";
            if (deadline.length() >= 10 && deadline.substr(0, 10) == today) {
                todayTasks++;
            }
        }
    }
    tasksCard.setCount(taskCount);
    req.action = "meeting_list";
    resp = clientPtr->sendRequest(req);
    if (resp.success) {
        meetingCount = 0;
        todayMeetings = 0;
        time_t now = time(nullptr);
        tm* ltm = localtime(&now);
        stringstream todayStr;
        todayStr << (1900 + ltm->tm_year) << "-" << setfill('0') << setw(2) << (ltm->tm_mon + 1) << "-" << setw(2) << ltm->tm_mday;
        string today = todayStr.str();
        for (const auto& meeting : resp.dataList) {
            meetingCount++;
            string startTime = meeting.count("start_time") ? meeting.at("start_time") : "";
            if (startTime.length() >= 10 && startTime.substr(0, 10) == today) {
                todayMeetings++;
            }
        }
    }
    meetingsCard.setCount(meetingCount);
    req.action = "note_list";
    resp = clientPtr->sendRequest(req);
    if (resp.success) {
        noteCount = resp.dataList.size();
    }
    notesCard.setCount(noteCount);
    req.action = "report_list";
    resp = clientPtr->sendRequest(req);
    if (resp.success) {
        reportCount = resp.dataList.size();
    }
    reportsCard.setCount(reportCount);
    updateWidgets();
}
void MainScreen::handleEvent(sf::Event& event, sf::RenderWindow& window) {
}
void MainScreen::update(sf::RenderWindow& window) {
    float deltaTime = animClock.restart().asSeconds();
    animationTime += deltaTime;
    if (refreshClock.getElapsedTime().asSeconds() >= refreshInterval) {
        loadStatistics();
        refreshClock.restart();
    }
    tasksCard.updateAnimation(deltaTime);
    meetingsCard.updateAnimation(deltaTime);
    notesCard.updateAnimation(deltaTime);
    reportsCard.updateAnimation(deltaTime);
    quickTip.update(deltaTime);
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);
    stringstream timeStr;
    timeStr << setfill('0') << setw(2) << ltm->tm_hour << ":" << setw(2) << ltm->tm_min << ":" << setw(2) << ltm->tm_sec;
    timeText.setString(timeStr.str());
    sf::FloatRect timeBounds = timeText.getLocalBounds();
    timeText.setPosition(800 - timeBounds.width - 25, 36);
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    if (tasksCard.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Tasks;
        changeScreen = true;
    }
    if (meetingsCard.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Meetings;
        changeScreen = true;
    }
    if (notesCard.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Notes;
        changeScreen = true;
    }
    if (reportsCard.isClicked(mousePos, mousePressed)) {
        nextScreen = ScreenType::Reports;
        changeScreen = true;
    }
    if (logoutButton.isClicked(mousePos, mousePressed)) {
        ClientRequest req;
        req.action = "logout";
        clientPtr->sendRequest(req);
        clientPtr->setSessionToken("");
        nextScreen = ScreenType::Login;
        changeScreen = true;
    }
}
void MainScreen::draw(sf::RenderWindow& window) {
    window.draw(headerBg);
    window.draw(headerDecor);
    window.draw(titleText);
    window.draw(userText);
    window.draw(dateText);
    window.draw(timeText);
    tasksCard.draw(window);
    meetingsCard.draw(window);
    notesCard.draw(window);
    reportsCard.draw(window);
    window.draw(statPanel);
    window.draw(statTitle);
    todayTasksWidget.draw(window);
    todayMeetingsWidget.draw(window);
    completedWidget.draw(window);
    productivityWidget.draw(window);
    quickTip.draw(window);
    window.draw(summaryPanel);
    window.draw(summaryTitle);
    window.draw(summaryLine1);
    window.draw(summaryLine2);
    window.draw(summaryLine3);
    window.draw(summaryLine4);
    logoutButton.draw(window);
}
ScreenType MainScreen::getNextScreen() const {
    return nextScreen;
}
bool MainScreen::shouldChangeScreen() const {
    return changeScreen;
}
void MainScreen::resetScreenChange() {
    changeScreen = false;
    loadStatistics();
    refreshClock.restart();
}
void MainScreen::setUserName(const string& name) {
    userName = name;
    string userStr = "Пользователь: " + (name.empty() ? "Гость" : name);
    userText.setString(sf::String::fromUtf8(userStr.begin(), userStr.end()));
}
