#include "Prescription.h"

Prescription::Prescription(int rxId, int apptId, int pId, int dId, std::string d, std::string meds, std::string n)
    : prescriptionId(rxId), appointmentId(apptId), patientId(pId), doctorId(dId), date(d), medicines(meds), notes(n) {
}

int Prescription::getId() const { return prescriptionId; }
int Prescription::getAppointmentId() const { return appointmentId; }
int Prescription::getPatientId() const { return patientId; }
int Prescription::getDoctorId() const { return doctorId; }
std::string Prescription::getDate() const { return date; }
std::string Prescription::getMedicines() const { return medicines; }
std::string Prescription::getNotes() const { return notes; }

std::ostream& operator<<(std::ostream& os, const Prescription& p) {
    os << "Rx ID: " << p.prescriptionId << " | Appt ID: " << p.appointmentId
        << " | Date: " << p.date << "\nMedicines: " << p.medicines
        << "\nNotes: " << p.notes;
    return os;
}