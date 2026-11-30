#include <iostream>
#include <string>
using namespace std;

// Green phase: Implement email validation
bool isValidEmail(string email) {
    size_t at = email.find('@');

    // Check for @ and username
    if (at == string::npos || at == 0)
        return false;

    // Check for more than one @
    if (email.find('@', at + 1) != string::npos)
        return false;

    // Extract domain
    string domain = email.substr(at + 1);

    if (domain.empty())
        return false;

    // Check for dot in domain
    size_t dot = domain.find('.');

    if (dot == string::npos || dot == 0)
        return false;

    // Check Top-Level Domain
    string tld = domain.substr(dot + 1);

    if (tld.length() < 2)
        return false;

    if (tld.find('.') != string::npos && tld.back() == '.')
        return false;

    return true;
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