#include <iostream>
#include <string>
using namespace std;

// Check username
bool hasValidUsername(string email, size_t at) {
    return at != string::npos && at != 0;
}

// Check multiple @ symbols
bool hasMultipleAt(string email, size_t at) {
    return email.find('@', at + 1) != string::npos;
}

// Check domain
bool hasValidDomain(string domain) {
    if (domain.empty())
        return false;

    size_t dot = domain.find('.');

    if (dot == string::npos || dot == 0)
        return false;

    string tld = domain.substr(dot + 1);

    if (tld.length() < 2)
        return false;

    if (tld.back() == '.')
        return false;

    return true;
}

// Email validation function
bool isValidEmail(string email) {
    size_t at = email.find('@');

    if (!hasValidUsername(email, at))
        return false;

    if (hasMultipleAt(email, at))
        return false;

    string domain = email.substr(at + 1);

    return hasValidDomain(domain);
}

int failedCount = 0;

// Test function
void check(string name, string email, bool expected) {
    bool actual = isValidEmail(email);

    if (actual == expected) {
        cout << "[ PASS ] " << name << endl;
    } else {
        cout << "[ FAIL ] " << name
             << " (expected: " << (expected ? "true" : "false")
             << ", actual: " << (actual ? "true" : "false")
             << ")" << endl;

        failedCount++;
    }
}

int main() {
    check("valid_email", "user@example.com", true);
    check("missing_at", "userexample.com", false);
    check("missing_username", "@example.com", false);
    check("missing_domain", "user@", false);
    check("short_domain", "user@x.c", false);

    cout << "\nFailed tests: " << failedCount << endl;

    return failedCount;
}