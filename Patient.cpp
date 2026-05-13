#include "Patient.h"
#include "Exceptions.h"

Patient::Patient(int i, std::string n, int a, char g, std::string c, std::string p, double bal)
    : Person(i, n, c, p), age(a), gender(g), balance(bal) {
}

double Patient::getBalance() const { return balance; }

Patient& Patient::operator+=(double amount) {
    balance += amount;
    return *this;
}

Patient& Patient::operator-=(double amount) {
    if (balance < amount) throw InsufficientFundsException();
    balance -= amount;
    return *this;
}

bool Patient::operator==(const Patient& other) const { return this->id == other.id; }
bool Patient::operator==(int searchId) const { return this->id == searchId; }

std::ostream& operator<<(std::ostream& os, const Patient& p) {
    os << "ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age
        << " | Balance: PKR " << p.balance;
    return os;
}

void Patient::display() const { std::cout << *this << "\n"; }
std::string Patient::getRole() const { return "Patient"; }