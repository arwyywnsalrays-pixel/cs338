#include <iostream>
#include <string>
using namespace std;

// Temporary implementation for Red phase
bool isValidEmail(string email) {
    return false;
}

int failedCount = 0;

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