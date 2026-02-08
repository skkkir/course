#include "MeetingService.h"
#include "Database.h"
#include "Security.h"

using namespace std;

Response MeetingService::createMeeting(int userId, const string& title, const string& description,
                                        const string& startTime, const string& endTime, const string& location) {
    Response response;
    
    string sanitizedTitle = Security::sanitizeInput(title);
    string sanitizedDesc = Security::sanitizeInput(description);
    string sanitizedStart = Security::sanitizeInput(startTime);
    string sanitizedEnd = Security::sanitizeInput(endTime);
    string sanitizedLocation = Security::sanitizeInput(location);
    
    if (sanitizedTitle.empty()) {
        response.success = false;
        response.message = "Название встречи не может быть пустым.";
        return response;
    }
    
    if (sanitizedStart.empty() || sanitizedEnd.empty()) {
        response.success = false;
        response.message = "Укажите время начала и окончания встречи.";
        return response;
    }
    
    Database& db = Database::getInstance();
    
    string result = db.executeScalar("create_meeting", {
        to_string(userId),
        sanitizedTitle,
        sanitizedDesc,
        sanitizedStart,
        sanitizedEnd,
        sanitizedLocation
    });
    
    if (result.empty()) {
        response.success = false;
        response.message = "Ошибка при создании встречи.";
        return response;
    }
    
    response.success = true;
    response.message = "Встреча создана.";
    response.data["meeting_id"] = result;
    
    return response;
}

Response MeetingService::getMeetings(int userId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    auto meetings = db.executeQuery("get_meetings_by_user", {to_string(userId)});
    
    response.success = true;
    response.message = "Список встреч получен.";
    response.dataList = meetings;
    
    return response;
}

Response MeetingService::getMeeting(int userId, int meetingId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    auto meeting = db.executeSingleRow("get_meeting_by_id", {to_string(meetingId), to_string(userId)});
    
    if (meeting.empty()) {
        response.success = false;
        response.message = "Встреча не найдена.";
        return response;
    }
    
    response.success = true;
    response.message = "Встреча получена.";
    response.data = meeting;
    
    return response;
}

Response MeetingService::updateMeeting(int userId, int meetingId, const string& title, const string& description,
                                        const string& startTime, const string& endTime, const string& location) {
    Response response;
    
    string sanitizedTitle = Security::sanitizeInput(title);
    string sanitizedDesc = Security::sanitizeInput(description);
    string sanitizedStart = Security::sanitizeInput(startTime);
    string sanitizedEnd = Security::sanitizeInput(endTime);
    string sanitizedLocation = Security::sanitizeInput(location);
    
    if (sanitizedTitle.empty()) {
        response.success = false;
        response.message = "Название встречи не может быть пустым.";
        return response;
    }
    
    Database& db = Database::getInstance();
    
    bool result = db.executeNonQuery("update_meeting", {
        to_string(meetingId),
        to_string(userId),
        sanitizedTitle,
        sanitizedDesc,
        sanitizedStart,
        sanitizedEnd,
        sanitizedLocation
    });
    
    if (!result) {
        response.success = false;
        response.message = "Ошибка при обновлении встречи.";
        return response;
    }
    
    response.success = true;
    response.message = "Встреча обновлена.";
    
    return response;
}

Response MeetingService::deleteMeeting(int userId, int meetingId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    bool result = db.executeNonQuery("delete_meeting", {to_string(meetingId), to_string(userId)});
    
    if (!result) {
        response.success = false;
        response.message = "Ошибка при удалении встречи.";
        return response;
    }
    
    response.success = true;
    response.message = "Встреча удалена.";
    
    return response;
}

Response MeetingService::getMeetingStats(int userId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    string upcoming = db.executeScalar("get_upcoming_meetings_count", {to_string(userId)});
    
    response.success = true;
    response.message = "Статистика получена.";
    response.data["upcoming_count"] = upcoming.empty() ? "0" : upcoming;
    
    return response;
}
