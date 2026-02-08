#ifndef MEETING_SERVICE_H
#define MEETING_SERVICE_H

#include "Protocol.h"
#include <string>

using namespace std;

class MeetingService {
public:
    Response createMeeting(int userId, const string& title, const string& description,
                           const string& startTime, const string& endTime, const string& location);
    Response getMeetings(int userId);
    Response getMeeting(int userId, int meetingId);
    Response updateMeeting(int userId, int meetingId, const string& title, const string& description,
                           const string& startTime, const string& endTime, const string& location);
    Response deleteMeeting(int userId, int meetingId);
    Response getMeetingStats(int userId);
};

#endif
