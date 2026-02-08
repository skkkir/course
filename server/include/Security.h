#ifndef SECURITY_H
#define SECURITY_H

#include <string>

using namespace std;

class Security {
public:
    static string generateSalt(int length);
    static string hashPassword(const string& password, const string& salt);
    static bool verifyPassword(const string& password, const string& salt, const string& hash);
    static string generateSessionToken();
    static bool validatePasswordStrength(const string& password);
    static string sanitizeInput(const string& input);
    static bool validateFullName(const string& fullName);
    
private:
    static string bytesToHex(const unsigned char* bytes, size_t length);
    static bool containsOnlyAllowedChars(const string& str, const string& allowed);
};

#endif
