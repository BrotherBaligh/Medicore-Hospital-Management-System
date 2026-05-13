#pragma once
#include <string>
#include <iostream>

class Bill {
private:
    int billId;
    int patientId;
    int appointmentId;
    double amount;
    std::string status;
    std::string date;

public:
    Bill(int bId = 0, int pId = 0, int apptId = 0, double amt = 0.0, std::string stat = "unpaid", std::string d = "");

    int getId() const;
    int getPatientId() const;
    int getAppointmentId() const;
    double getAmount() const;
    std::string getStatus() const;
    std::string getDate() const;

    void setStatus(const std::string& newStatus);

    friend std::ostream& operator<<(std::ostream& os, const Bill& b);
};