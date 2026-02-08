#ifndef REQUEST_HANDLER_H
#define REQUEST_HANDLER_H

#include "Protocol.h"
#include "AuthService.h"
#include "TaskService.h"
#include "MeetingService.h"
#include "NoteService.h"
#include "ReportService.h"
#include <string>

using namespace std;

class RequestHandler {
public:
    RequestHandler();
    Response handleRequest(const Request& request);
    
private:
    AuthService authService;
    TaskService taskService;
    MeetingService meetingService;
    NoteService noteService;
    ReportService reportService;
    
    Response handleAuth(const Request& request);
    Response handleTasks(const Request& request, int userId);
    Response handleMeetings(const Request& request, int userId);
    Response handleNotes(const Request& request, int userId);
    Response handleReports(const Request& request, int userId);
};

#endif
