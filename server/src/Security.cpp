#include "Security.h"
#include "Config.h"
#include <openssl/sha.h>
#include <openssl/rand.h>
#include <openssl/evp.h>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <vector>

using namespace std;

string Security::bytesToHex(const unsigned char* bytes, size_t length) {
    stringstream ss;
    ss << hex << setfill('0');
    for (size_t i = 0; i < length; i++) {
        ss << setw(2) << static_cast<int>(bytes[i]);
    }
    return ss.str();
}

string Security::generateSalt(int length) {
    vector<unsigned char> buffer(length);
    RAND_bytes(buffer.data(), length);
    return bytesToHex(buffer.data(), length);
}

string Security::hashPassword(const string& password, const string& salt) {
    string combined = salt + password + salt;
    
    unsigned char hash1[SHA256_DIGEST_LENGTH];
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx, combined.c_str(), combined.length());
    EVP_DigestFinal_ex(ctx, hash1, nullptr);
    
    for (int i = 0; i < 10000; i++) {
        EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
        EVP_DigestUpdate(ctx, hash1, SHA256_DIGEST_LENGTH);
        EVP_DigestUpdate(ctx, salt.c_str(), salt.length());
        EVP_DigestFinal_ex(ctx, hash1, nullptr);
    }
    
    EVP_MD_CTX_free(ctx);
    
    return bytesToHex(hash1, SHA256_DIGEST_LENGTH);
}

bool Security::verifyPassword(const string& password, const string& salt, const string& hash) {
    string computedHash = hashPassword(password, salt);
    
    if (computedHash.length() != hash.length()) {
        return false;
    }
    
    volatile int result = 0;
    for (size_t i = 0; i < computedHash.length(); i++) {
        result |= computedHash[i] ^ hash[i];
    }
    
    return result == 0;
}

string Security::generateSessionToken() {
    vector<unsigned char> buffer(64);
    RAND_bytes(buffer.data(), 64);
    return bytesToHex(buffer.data(), 64);
}

bool Security::validatePasswordStrength(const string& password) {
    Config& config = Config::getInstance();
    int minLength = config.getMinPasswordLength();
    
    if (static_cast<int>(password.length()) < minLength) {
        return false;
    }
    
    bool hasUpper = false;
    bool hasLower = false;
    bool hasDigit = false;
    bool hasSpecial = false;
    
    for (char c : password) {
        if (isupper(c)) hasUpper = true;
        else if (islower(c)) hasLower = true;
        else if (isdigit(c)) hasDigit = true;
        else hasSpecial = true;
    }
    
    return hasUpper && hasLower && hasDigit && hasSpecial;
}

string Security::sanitizeInput(const string& input) {
    string result;
    result.reserve(input.length());
    
    for (char c : input) {
        if (c == '<' || c == '>' || c == '&' || c == '"' || c == '\'' || c == '\\' || c == ';') {
            continue;
        }
        if (c == '\0') {
            continue;
        }
        result += c;
    }
    
    size_t start = result.find_first_not_of(" \t\r\n");
    size_t end = result.find_last_not_of(" \t\r\n");
    
    if (start == string::npos) {
        return "";
    }
    
    return result.substr(start, end - start + 1);
}

bool Security::containsOnlyAllowedChars(const string& str, const string& allowed) {
    for (char c : str) {
        bool found = false;
        for (char a : allowed) {
            if (c == a) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

bool Security::validateFullName(const string& fullName) {
    if (fullName.length() < 5 || fullName.length() > 100) {
        return false;
    }
    
    string allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
                     "абвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
                     " -";
    
    int spaceCount = 0;
    for (char c : fullName) {
        if (c == ' ') {
            spaceCount++;
        }
    }
    
    if (spaceCount < 1) {
        return false;
    }
    
    return true;
}
