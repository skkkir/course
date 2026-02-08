#ifndef TASK_SERVICE_H
#define TASK_SERVICE_H

#include "Protocol.h"
#include <string>

using namespace std;

class TaskService {
public:
    Response createTask(int userId, const string& title, const string& description, 
                        int priority, const string& status, const string& deadline);
    Response getTasks(int userId);
    Response getTask(int userId, int taskId);
    Response updateTask(int userId, int taskId, const string& title, const string& description,
                        int priority, const string& status, const string& deadline);
    Response deleteTask(int userId, int taskId);
    Response getTaskStats(int userId);
};

#endif
