#ifndef REPORT_SERVICE_H
#define REPORT_SERVICE_H

#include "Protocol.h"
#include <string>

using namespace std;

class ReportService {
public:
    Response generateWeeklyReport(int userId);
    Response getReports(int userId);
    Response getReport(int userId, int reportId);
    Response deleteReport(int userId, int reportId);
};

#endif
