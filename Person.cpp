#include "Person.h"

Person::Person(int i, std::string n, std::string c, std::string p)
    : id(i), name(n), contact(c), password(p) {
}

int Person::getId() const { return id; }
std::string Person::getName() const { return name; }
std::string Person::getPassword() const { return password; }