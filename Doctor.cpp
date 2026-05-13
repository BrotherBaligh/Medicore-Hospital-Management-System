#include "Doctor.h"

Doctor::Doctor(int i, std::string n, std::string spec, std::string c, std::string p, double f)
    : Person(i, n, c, p), specialization(spec), fee(f) {
}

std::string Doctor::getSpecialization() const { return specialization; }
double Doctor::getFee() const { return fee; }

bool Doctor::operator==(const Doctor& other) const { return this->id == other.id; }
bool Doctor::operator==(int searchId) const { return this->id == searchId; }

std::ostream& operator<<(std::ostream& os, const Doctor& d) {
    os << "ID: " << d.id << " | Dr. " << d.name << " | Specialization: "
        << d.specialization << " | Fee: PKR " << d.fee;
    return os;
}

void Doctor::display() const { std::cout << *this << "\n"; }
std::string Doctor::getRole() const { return "Doctor"; }