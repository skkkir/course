#include "TaskService.h"
#include "Database.h"
#include "Security.h"

using namespace std;

Response TaskService::createTask(int userId, const string& title, const string& description,
                                  int priority, const string& status, const string& deadline) {
    Response response;
    
    string sanitizedTitle = Security::sanitizeInput(title);
    string sanitizedDesc = Security::sanitizeInput(description);
    string sanitizedStatus = Security::sanitizeInput(status);
    string sanitizedDeadline = Security::sanitizeInput(deadline);
    
    if (sanitizedTitle.empty()) {
        response.success = false;
        response.message = "Название задачи не может быть пустым.";
        return response;
    }
    
    if (priority < 1 || priority > 5) {
        priority = 1;
    }
    
    if (sanitizedStatus.empty()) {
        sanitizedStatus = "pending";
    }
    
    Database& db = Database::getInstance();
    
    string result = db.executeScalar("create_task", {
        to_string(userId),
        sanitizedTitle,
        sanitizedDesc,
        to_string(priority),
        sanitizedStatus,
        sanitizedDeadline.empty() ? "" : sanitizedDeadline
    });
    
    if (result.empty()) {
        response.success = false;
        response.message = "Ошибка при создании задачи.";
        return response;
    }
    
    response.success = true;
    response.message = "Задача создана.";
    response.data["task_id"] = result;
    
    return response;
}

Response TaskService::getTasks(int userId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    auto tasks = db.executeQuery("get_tasks_by_user", {to_string(userId)});
    
    response.success = true;
    response.message = "Список задач получен.";
    response.dataList = tasks;
    
    return response;
}

Response TaskService::getTask(int userId, int taskId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    auto task = db.executeSingleRow("get_task_by_id", {to_string(taskId), to_string(userId)});
    
    if (task.empty()) {
        response.success = false;
        response.message = "Задача не найдена.";
        return response;
    }
    
    response.success = true;
    response.message = "Задача получена.";
    response.data = task;
    
    return response;
}

Response TaskService::updateTask(int userId, int taskId, const string& title, const string& description,
                                  int priority, const string& status, const string& deadline) {
    Response response;
    
    string sanitizedTitle = Security::sanitizeInput(title);
    string sanitizedDesc = Security::sanitizeInput(description);
    string sanitizedStatus = Security::sanitizeInput(status);
    string sanitizedDeadline = Security::sanitizeInput(deadline);
    
    if (sanitizedTitle.empty()) {
        response.success = false;
        response.message = "Название задачи не может быть пустым.";
        return response;
    }
    
    if (priority < 1 || priority > 5) {
        priority = 1;
    }
    
    Database& db = Database::getInstance();
    
    bool result = db.executeNonQuery("update_task", {
        to_string(taskId),
        to_string(userId),
        sanitizedTitle,
        sanitizedDesc,
        to_string(priority),
        sanitizedStatus,
        sanitizedDeadline.empty() ? "" : sanitizedDeadline
    });
    
    if (!result) {
        response.success = false;
        response.message = "Ошибка при обновлении задачи.";
        return response;
    }
    
    response.success = true;
    response.message = "Задача обновлена.";
    
    return response;
}

Response TaskService::deleteTask(int userId, int taskId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    bool result = db.executeNonQuery("delete_task", {to_string(taskId), to_string(userId)});
    
    if (!result) {
        response.success = false;
        response.message = "Ошибка при удалении задачи.";
        return response;
    }
    
    response.success = true;
    response.message = "Задача удалена.";
    
    return response;
}

Response TaskService::getTaskStats(int userId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    string pending = db.executeScalar("get_pending_tasks_count", {to_string(userId)});
    string completed = db.executeScalar("get_completed_tasks_count", {to_string(userId)});
    
    response.success = true;
    response.message = "Статистика получена.";
    response.data["pending_count"] = pending.empty() ? "0" : pending;
    response.data["completed_count"] = completed.empty() ? "0" : completed;
    
    return response;
}
