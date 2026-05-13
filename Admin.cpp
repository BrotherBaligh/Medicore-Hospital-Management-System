#include "Admin.h"

Admin::Admin(int id, std::string n, std::string p) : Person(id, n, "", p) {}

void Admin::display() const {
    std::cout << "Admin ID: " << id << " | Name: " << name << "\n";
}

std::string Admin::getRole() const { return "Admin"; }