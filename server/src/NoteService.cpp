#include "NoteService.h"
#include "Database.h"
#include "Security.h"

using namespace std;

Response NoteService::createNote(int userId, const string& title, const string& content) {
    Response response;
    
    string sanitizedTitle = Security::sanitizeInput(title);
    string sanitizedContent = Security::sanitizeInput(content);
    
    if (sanitizedTitle.empty()) {
        response.success = false;
        response.message = "Название заметки не может быть пустым.";
        return response;
    }
    
    Database& db = Database::getInstance();
    
    string result = db.executeScalar("create_note", {
        to_string(userId),
        sanitizedTitle,
        sanitizedContent
    });
    
    if (result.empty()) {
        response.success = false;
        response.message = "Ошибка при создании заметки.";
        return response;
    }
    
    response.success = true;
    response.message = "Заметка создана.";
    response.data["note_id"] = result;
    
    return response;
}

Response NoteService::getNotes(int userId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    auto notes = db.executeQuery("get_notes_by_user", {to_string(userId)});
    
    response.success = true;
    response.message = "Список заметок получен.";
    response.dataList = notes;
    
    return response;
}

Response NoteService::getNote(int userId, int noteId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    auto note = db.executeSingleRow("get_note_by_id", {to_string(noteId), to_string(userId)});
    
    if (note.empty()) {
        response.success = false;
        response.message = "Заметка не найдена.";
        return response;
    }
    
    response.success = true;
    response.message = "Заметка получена.";
    response.data = note;
    
    return response;
}

Response NoteService::updateNote(int userId, int noteId, const string& title, const string& content) {
    Response response;
    
    string sanitizedTitle = Security::sanitizeInput(title);
    string sanitizedContent = Security::sanitizeInput(content);
    
    if (sanitizedTitle.empty()) {
        response.success = false;
        response.message = "Название заметки не может быть пустым.";
        return response;
    }
    
    Database& db = Database::getInstance();
    
    bool result = db.executeNonQuery("update_note", {
        to_string(noteId),
        to_string(userId),
        sanitizedTitle,
        sanitizedContent
    });
    
    if (!result) {
        response.success = false;
        response.message = "Ошибка при обновлении заметки.";
        return response;
    }
    
    response.success = true;
    response.message = "Заметка обновлена.";
    
    return response;
}

Response NoteService::deleteNote(int userId, int noteId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    bool result = db.executeNonQuery("delete_note", {to_string(noteId), to_string(userId)});
    
    if (!result) {
        response.success = false;
        response.message = "Ошибка при удалении заметки.";
        return response;
    }
    
    response.success = true;
    response.message = "Заметка удалена.";
    
    return response;
}

Response NoteService::getNoteStats(int userId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    string count = db.executeScalar("get_notes_count", {to_string(userId)});
    
    response.success = true;
    response.message = "Статистика получена.";
    response.data["notes_count"] = count.empty() ? "0" : count;
    
    return response;
}
