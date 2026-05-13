#pragma once
#include <string>
#include <iostream>

class Prescription {
private:
    int prescriptionId;
    int appointmentId;
    int patientId;
    int doctorId;
    std::string date;
    std::string medicines;
    std::string notes;

public:
    Prescription(int rxId = 0, int apptId = 0, int pId = 0, int dId = 0, std::string d = "", std::string meds = "", std::string n = "");

    int getId() const;
    int getAppointmentId() const;
    int getPatientId() const;
    int getDoctorId() const;
    std::string getDate() const;
    std::string getMedicines() const;
    std::string getNotes() const;

    friend std::ostream& operator<<(std::ostream& os, const Prescription& p);
};