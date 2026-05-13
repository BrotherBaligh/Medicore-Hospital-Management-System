#pragma once
#include "Person.h"
#include <iostream>

class Doctor : public Person {
private:
    std::string specialization;
    double fee;

public:
    Doctor(int id = 0, std::string n = "", std::string spec = "", std::string c = "", std::string p = "", double f = 0.0);

    std::string getSpecialization() const;
    double getFee() const;

    bool operator==(const Doctor& other) const;
    bool operator==(int searchId) const;

    friend std::ostream& operator<<(std::ostream& os, const Doctor& d);

    void display() const override;
    std::string getRole() const override;
};