#include "Bill.h"

Bill::Bill(int bId, int pId, int apptId, double amt, std::string stat, std::string d)
    : billId(bId), patientId(pId), appointmentId(apptId), amount(amt), status(stat), date(d) {
}

int Bill::getId() const { return billId; }
int Bill::getPatientId() const { return patientId; }
int Bill::getAppointmentId() const { return appointmentId; }
double Bill::getAmount() const { return amount; }
std::string Bill::getStatus() const { return status; }
std::string Bill::getDate() const { return date; }

void Bill::setStatus(const std::string& newStatus) { status = newStatus; }

std::ostream& operator<<(std::ostream& os, const Bill& b) {
    os << "Bill ID: " << b.billId << " | Appt ID: " << b.appointmentId
        << " | Amount: PKR " << b.amount << " | Status: " << b.status
        << " | Date: " << b.date;
    return os;
}