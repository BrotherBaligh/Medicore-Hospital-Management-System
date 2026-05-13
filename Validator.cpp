#include "Validator.h"
#include <cctype>

bool Validator::isValidDate(const std::string& date) {
    if (date.length() != 10 || date[2] != '-' || date[5] != '-') return false;

    int day = std::stoi(date.substr(0, 2));
    int month = std::stoi(date.substr(3, 2));
    int year = std::stoi(date.substr(6, 4));

    if (year < 2026) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;

    return true;
}

bool Validator::isValidTimeSlot(const std::string& slot) {
    const std::string validSlots[] = { "09:00", "10:00", "11:00", "12:00", "13:00", "14:00", "15:00", "16:00" };
    for (int i = 0; i < 8; ++i) {
        if (slot == *(validSlots + i)) return true;
    }
    return false;
}

bool Validator::isValidContact(const std::string& contact) {
    if (contact.length() != 11) return false;
    for (char c : contact) {
        if (!std::isdigit(c)) return false;
    }
    return true;
}

bool Validator::isValidPassword(const std::string& password) {
    return password.length() >= 6;
}

bool Validator::isPositiveFloat(double value) {
    return value > 0.0;
}