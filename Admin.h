#pragma once
#include "Person.h"
#include <iostream>

class Admin : public Person {
public:
    Admin(int id = 0, std::string n = "", std::string p = "");
    void display() const override;
    std::string getRole() const override;
};