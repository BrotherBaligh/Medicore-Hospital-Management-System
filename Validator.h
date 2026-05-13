#pragma once
#include <string>

class Validator {
public:
    static bool isValidDate(const std::string& date);
    static bool isValidTimeSlot(const std::string& slot);
    static bool isValidContact(const std::string& contact);
    static bool isValidPassword(const std::string& password);
    static bool isPositiveFloat(double value);
};