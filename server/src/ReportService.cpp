#include "ReportService.h"
#include "Database.h"
#include <sstream>
#include <ctime>

using namespace std;

Response ReportService::generateWeeklyReport(int userId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    auto stats = db.executeSingleRow("get_weekly_stats", {to_string(userId)});
    
    if (stats.empty()) {
        response.success = false;
        response.message = "Ошибка при генерации отчёта.";
        return response;
    }
    
    time_t now = time(nullptr);
    char dateStr[64];
    struct tm* tmInfo = localtime(&now);
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d %H:%M:%S", tmInfo);
    
    stringstream reportData;
    reportData << "Дата создания: " << dateStr << "\n";
    reportData << "Создано задач за неделю: " << stats["tasks_created"] << "\n";
    reportData << "Выполнено задач за неделю: " << stats["tasks_completed"] << "\n";
    reportData << "Проведено встреч за неделю: " << stats["meetings_held"] << "\n";
    reportData << "Создано заметок за неделю: " << stats["notes_created"];
    
    string result = db.executeScalar("create_report", {
        to_string(userId),
        "weekly",
        reportData.str()
    });
    
    if (result.empty()) {
        response.success = false;
        response.message = "Ошибка при сохранении отчёта.";
        return response;
    }
    
    response.success = true;
    response.message = "Отчёт создан.";
    response.data["report_id"] = result;
    response.data["report_data"] = reportData.str();
    response.data["tasks_created"] = stats["tasks_created"];
    response.data["tasks_completed"] = stats["tasks_completed"];
    response.data["meetings_held"] = stats["meetings_held"];
    response.data["notes_created"] = stats["notes_created"];
    
    return response;
}

Response ReportService::getReports(int userId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    auto reports = db.executeQuery("get_reports_by_user", {to_string(userId)});
    
    response.success = true;
    response.message = "Список отчётов получен.";
    response.dataList = reports;
    
    return response;
}

Response ReportService::getReport(int userId, int reportId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    auto report = db.executeSingleRow("get_report_by_id", {to_string(reportId), to_string(userId)});
    
    if (report.empty()) {
        response.success = false;
        response.message = "Отчёт не найден.";
        return response;
    }
    
    response.success = true;
    response.message = "Отчёт получен.";
    response.data = report;
    
    return response;
}

Response ReportService::deleteReport(int userId, int reportId) {
    Response response;
    
    Database& db = Database::getInstance();
    
    bool result = db.executeNonQuery("delete_report", {to_string(reportId), to_string(userId)});
    
    if (!result) {
        response.success = false;
        response.message = "Ошибка при удалении отчёта.";
        return response;
    }
    
    response.success = true;
    response.message = "Отчёт удалён.";
    
    return response;
}
