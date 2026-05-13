#pragma once
#include "Person.h"
#include <iostream>

class Patient : public Person {
private:
    int age;
    char gender;
    double balance;

public:
    Patient(int id = 0, std::string n = "", int a = 0, char g = 'U', std::string c = "", std::string p = "", double bal = 0.0);

    double getBalance() const;

    Patient& operator+=(double amount);
    Patient& operator-=(double amount);
    bool operator==(const Patient& other) const;
    bool operator==(int searchId) const;

    friend std::ostream& operator<<(std::ostream& os, const Patient& p);

    void display() const override;
    std::string getRole() const override;
};