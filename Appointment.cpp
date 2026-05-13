#include "Appointment.h"

Appointment::Appointment(int apptId, int pId, int dId, std::string d, std::string slot, std::string stat)
    : appointmentId(apptId), patientId(pId), doctorId(dId), date(d), timeSlot(slot), status(stat) {
}

int Appointment::getId() const { return appointmentId; }
int Appointment::getPatientId() const { return patientId; }
int Appointment::getDoctorId() const { return doctorId; }
std::string Appointment::getDate() const { return date; }
std::string Appointment::getTimeSlot() const { return timeSlot; }
std::string Appointment::getStatus() const { return status; }

void Appointment::setStatus(const std::string& newStatus) { status = newStatus; }

bool Appointment::operator==(const Appointment& other) const {
    return (this->doctorId == other.doctorId &&
        this->date == other.date &&
        this->timeSlot == other.timeSlot &&
        this->status != "cancelled" &&
        other.status != "cancelled");
}

std::ostream& operator<<(std::ostream& os, const Appointment& a) {
    os << "Appt ID: " << a.appointmentId << " | Patient ID: " << a.patientId
        << " | Doctor ID: " << a.doctorId << " | Date: " << a.date
        << " | Slot: " << a.timeSlot << " | Status: " << a.status;
    return os;
}