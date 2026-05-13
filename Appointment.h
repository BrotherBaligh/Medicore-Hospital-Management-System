#pragma once
#include <string>
#include <iostream>

class Appointment {
private:
    int appointmentId;
    int patientId;
    int doctorId;
    std::string date;
    std::string timeSlot;
    std::string status;

public:
    Appointment(int apptId = 0, int pId = 0, int dId = 0, std::string d = "", std::string slot = "", std::string stat = "pending");

    int getId() const;
    int getPatientId() const;
    int getDoctorId() const;
    std::string getDate() const;
    std::string getTimeSlot() const;
    std::string getStatus() const;

    void setStatus(const std::string& newStatus);

    bool operator==(const Appointment& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Appointment& a);
};