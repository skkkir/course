#include "AuthService.h"
#include "Database.h"
#include "Security.h"
#include "Config.h"
#include <ctime>

using namespace std;

bool AuthService::isUserExists(const string& fullName) {
    Database& db = Database::getInstance();
    string count = db.executeScalar("check_user_exists", {fullName});
    return count != "0" && !count.empty();
}

string AuthService::createSession(int userId) {
    Database& db = Database::getInstance();
    Config& config = Config::getInstance();
    
    db.executeNonQuery("delete_user_sessions", {to_string(userId)});
    
    string token = Security::generateSessionToken();
    
    time_t now = time(nullptr);
    time_t expires = now + (config.getSessionDurationHours() * 3600);
    
    char expiresStr[64];
    struct tm* tmInfo = localtime(&expires);
    strftime(expiresStr, sizeof(expiresStr), "%Y-%m-%d %H:%M:%S", tmInfo);
    
    db.executeNonQuery("create_session", {to_string(userId), token, string(expiresStr)});
    
    return token;
}

Response AuthService::registerUser(const string& fullName, const string& password) {
    Response response;
    
    string sanitizedName = Security::sanitizeInput(fullName);
    
    if (!Security::validateFullName(sanitizedName)) {
        response.success = false;
        response.message = "Некорректное ФИО. Введите полное имя (минимум имя и фамилия).";
        return response;
    }
    
    if (!Security::validatePasswordStrength(password)) {
        response.success = false;
        response.message = "Пароль должен содержать минимум 8 символов, включая заглавные и строчные буквы, цифры и специальные символы.";
        return response;
    }
    
    if (isUserExists(sanitizedName)) {
        response.success = false;
        response.message = "Пользователь с таким ФИО уже существует.";
        return response;
    }
    
    Database& db = Database::getInstance();
    Config& config = Config::getInstance();
    
    string salt = Security::generateSalt(config.getSaltLength());
    string passwordHash = Security::hashPassword(password, salt);
    
    string result = db.executeScalar("register_user", {sanitizedName, passwordHash, salt});
    
    if (result.empty()) {
        response.success = false;
        response.message = "Ошибка при регистрации. Попробуйте позже.";
        return response;
    }
    
    int userId = stoi(result);
    string sessionToken = createSession(userId);
    
    response.success = true;
    response.message = "Регистрация успешна.";
    response.data["session_token"] = sessionToken;
    response.data["user_name"] = sanitizedName;
    
    return response;
}

Response AuthService::loginUser(const string& fullName, const string& password) {
    Response response;
    
    string sanitizedName = Security::sanitizeInput(fullName);
    
    Database& db = Database::getInstance();
    
    auto userData = db.executeSingleRow("get_user_by_name", {sanitizedName});
    
    if (userData.empty()) {
        response.success = false;
        response.message = "Неверное ФИО или пароль.";
        return response;
    }
    
    string storedHash = userData["password_hash"];
    string salt = userData["salt"];
    
    if (!Security::verifyPassword(password, salt, storedHash)) {
        response.success = false;
        response.message = "Неверное ФИО или пароль.";
        return response;
    }
    
    int userId = stoi(userData["id"]);
    string sessionToken = createSession(userId);
    
    response.success = true;
    response.message = "Вход выполнен успешно.";
    response.data["session_token"] = sessionToken;
    response.data["user_name"] = userData["full_name"];
    
    return response;
}

Response AuthService::logoutUser(const string& sessionToken) {
    Response response;
    
    Database& db = Database::getInstance();
    db.executeNonQuery("delete_session", {sessionToken});
    
    response.success = true;
    response.message = "Выход выполнен.";
    
    return response;
}

Response AuthService::validateSession(const string& sessionToken) {
    Response response;
    
    Database& db = Database::getInstance();
    
    db.executeNonQuery("delete_expired_sessions", {});
    
    auto sessionData = db.executeSingleRow("validate_session", {sessionToken});
    
    if (sessionData.empty()) {
        response.success = false;
        response.message = "Сессия недействительна или истекла.";
        return response;
    }
    
    response.success = true;
    response.message = "Сессия действительна.";
    response.data["user_id"] = sessionData["user_id"];
    response.data["user_name"] = sessionData["full_name"];
    
    return response;
}

int AuthService::getUserIdFromSession(const string& sessionToken) {
    Database& db = Database::getInstance();
    
    auto sessionData = db.executeSingleRow("validate_session", {sessionToken});
    
    if (sessionData.empty()) {
        return -1;
    }
    
    return stoi(sessionData["user_id"]);
}

string AuthService::getUserNameFromSession(const string& sessionToken) {
    Database& db = Database::getInstance();
    
    auto sessionData = db.executeSingleRow("validate_session", {sessionToken});
    
    if (sessionData.empty()) {
        return "";
    }
    
    return sessionData["full_name"];
}
