#pragma once
#include <exception>
#include <string>

class HospitalException : public std::exception {
protected:
    std::string message;
public:
    HospitalException(const std::string& msg) : message(msg) {}
    virtual const char* what() const noexcept override { return message.c_str(); }
};

class FileNotFoundException : public HospitalException {
public: FileNotFoundException(const std::string& file) : HospitalException("File not found: " + file) {}
};

class InsufficientFundsException : public HospitalException {
public: InsufficientFundsException() : HospitalException("Insufficient funds for this transaction.") {}
};

class InvalidInputException : public HospitalException {
public: InvalidInputException(const std::string& msg) : HospitalException("Invalid Input: " + msg) {}
};

class SlotUnavailableException : public HospitalException {
public: SlotUnavailableException() : HospitalException("The selected time slot is already booked.") {}
};