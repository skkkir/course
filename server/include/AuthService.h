#ifndef AUTH_SERVICE_H
#define AUTH_SERVICE_H

#include "Protocol.h"
#include <string>

using namespace std;

class AuthService {
public:
    Response registerUser(const string& fullName, const string& password);
    Response loginUser(const string& fullName, const string& password);
    Response logoutUser(const string& sessionToken);
    Response validateSession(const string& sessionToken);
    int getUserIdFromSession(const string& sessionToken);
    string getUserNameFromSession(const string& sessionToken);
    
private:
    bool isUserExists(const string& fullName);
    string createSession(int userId);
};

#endif
