#include "RequestHandler.h"
#include <iostream>

using namespace std;

RequestHandler::RequestHandler() {
}

Response RequestHandler::handleRequest(const Request& request) {
    Response response;
    
    if (request.action == "register") {
        string fullName = request.data.count("full_name") ? request.data.at("full_name") : "";
        string password = request.data.count("password") ? request.data.at("password") : "";
        return authService.registerUser(fullName, password);
    }
    
    if (request.action == "login") {
        string fullName = request.data.count("full_name") ? request.data.at("full_name") : "";
        string password = request.data.count("password") ? request.data.at("password") : "";
        return authService.loginUser(fullName, password);
    }
    
    if (request.action == "logout") {
        return authService.logoutUser(request.sessionToken);
    }
    
    int userId = authService.getUserIdFromSession(request.sessionToken);
    if (userId < 0) {
        response.success = false;
        response.message = "Необходима авторизация.";
        return response;
    }
    
    if (request.action.substr(0, 4) == "task") {
        return handleTasks(request, userId);
    }
    
    if (request.action.substr(0, 7) == "meeting") {
        return handleMeetings(request, userId);
    }
    
    if (request.action.substr(0, 4) == "note") {
        return handleNotes(request, userId);
    }
    
    if (request.action.substr(0, 6) == "report") {
        return handleReports(request, userId);
    }
    
    response.success = false;
    response.message = "Неизвестное действие.";
    return response;
}

Response RequestHandler::handleTasks(const Request& request, int userId) {
    if (request.action == "task_create") {
        string title = request.data.count("title") ? request.data.at("title") : "";
        string description = request.data.count("description") ? request.data.at("description") : "";
        int priority = request.data.count("priority") ? stoi(request.data.at("priority")) : 1;
        string status = request.data.count("status") ? request.data.at("status") : "pending";
        string deadline = request.data.count("deadline") ? request.data.at("deadline") : "";
        return taskService.createTask(userId, title, description, priority, status, deadline);
    }
    
    if (request.action == "task_list") {
        return taskService.getTasks(userId);
    }
    
    if (request.action == "task_get") {
        int taskId = request.data.count("task_id") ? stoi(request.data.at("task_id")) : 0;
        return taskService.getTask(userId, taskId);
    }
    
    if (request.action == "task_update") {
        int taskId = request.data.count("task_id") ? stoi(request.data.at("task_id")) : 0;
        string title = request.data.count("title") ? request.data.at("title") : "";
        string description = request.data.count("description") ? request.data.at("description") : "";
        int priority = request.data.count("priority") ? stoi(request.data.at("priority")) : 1;
        string status = request.data.count("status") ? request.data.at("status") : "pending";
        string deadline = request.data.count("deadline") ? request.data.at("deadline") : "";
        return taskService.updateTask(userId, taskId, title, description, priority, status, deadline);
    }
    
    if (request.action == "task_delete") {
        int taskId = request.data.count("task_id") ? stoi(request.data.at("task_id")) : 0;
        return taskService.deleteTask(userId, taskId);
    }
    
    if (request.action == "task_stats") {
        return taskService.getTaskStats(userId);
    }
    
    Response response;
    response.success = false;
    response.message = "Неизвестное действие для задач.";
    return response;
}

Response RequestHandler::handleMeetings(const Request& request, int userId) {
    if (request.action == "meeting_create") {
        string title = request.data.count("title") ? request.data.at("title") : "";
        string description = request.data.count("description") ? request.data.at("description") : "";
        string startTime = request.data.count("start_time") ? request.data.at("start_time") : "";
        string endTime = request.data.count("end_time") ? request.data.at("end_time") : "";
        string location = request.data.count("location") ? request.data.at("location") : "";
        return meetingService.createMeeting(userId, title, description, startTime, endTime, location);
    }
    
    if (request.action == "meeting_list") {
        return meetingService.getMeetings(userId);
    }
    
    if (request.action == "meeting_get") {
        int meetingId = request.data.count("meeting_id") ? stoi(request.data.at("meeting_id")) : 0;
        return meetingService.getMeeting(userId, meetingId);
    }
    
    if (request.action == "meeting_update") {
        int meetingId = request.data.count("meeting_id") ? stoi(request.data.at("meeting_id")) : 0;
        string title = request.data.count("title") ? request.data.at("title") : "";
        string description = request.data.count("description") ? request.data.at("description") : "";
        string startTime = request.data.count("start_time") ? request.data.at("start_time") : "";
        string endTime = request.data.count("end_time") ? request.data.at("end_time") : "";
        string location = request.data.count("location") ? request.data.at("location") : "";
        return meetingService.updateMeeting(userId, meetingId, title, description, startTime, endTime, location);
    }
    
    if (request.action == "meeting_delete") {
        int meetingId = request.data.count("meeting_id") ? stoi(request.data.at("meeting_id")) : 0;
        return meetingService.deleteMeeting(userId, meetingId);
    }
    
    if (request.action == "meeting_stats") {
        return meetingService.getMeetingStats(userId);
    }
    
    Response response;
    response.success = false;
    response.message = "Неизвестное действие для встреч.";
    return response;
}

Response RequestHandler::handleNotes(const Request& request, int userId) {
    if (request.action == "note_create") {
        string title = request.data.count("title") ? request.data.at("title") : "";
        string content = request.data.count("content") ? request.data.at("content") : "";
        return noteService.createNote(userId, title, content);
    }
    
    if (request.action == "note_list") {
        return noteService.getNotes(userId);
    }
    
    if (request.action == "note_get") {
        int noteId = request.data.count("note_id") ? stoi(request.data.at("note_id")) : 0;
        return noteService.getNote(userId, noteId);
    }
    
    if (request.action == "note_update") {
        int noteId = request.data.count("note_id") ? stoi(request.data.at("note_id")) : 0;
        string title = request.data.count("title") ? request.data.at("title") : "";
        string content = request.data.count("content") ? request.data.at("content") : "";
        return noteService.updateNote(userId, noteId, title, content);
    }
    
    if (request.action == "note_delete") {
        int noteId = request.data.count("note_id") ? stoi(request.data.at("note_id")) : 0;
        return noteService.deleteNote(userId, noteId);
    }
    
    if (request.action == "note_stats") {
        return noteService.getNoteStats(userId);
    }
    
    Response response;
    response.success = false;
    response.message = "Неизвестное действие для заметок.";
    return response;
}

Response RequestHandler::handleReports(const Request& request, int userId) {
    if (request.action == "report_generate") {
        return reportService.generateWeeklyReport(userId);
    }
    
    if (request.action == "report_list") {
        return reportService.getReports(userId);
    }
    
    if (request.action == "report_get") {
        int reportId = request.data.count("report_id") ? stoi(request.data.at("report_id")) : 0;
        return reportService.getReport(userId, reportId);
    }
    
    if (request.action == "report_delete") {
        int reportId = request.data.count("report_id") ? stoi(request.data.at("report_id")) : 0;
        return reportService.deleteReport(userId, reportId);
    }
    
    Response response;
    response.success = false;
    response.message = "Неизвестное действие для отчётов.";
    return response;
}
