#pragma once
#include <string>

class Person {
protected:
    int id;
    std::string name;
    std::string contact;
    std::string password;

public:
    Person(int id, std::string n, std::string c, std::string p);
    virtual ~Person() {}

    int getId() const;
    std::string getName() const;
    std::string getPassword() const;

    virtual void display() const = 0;
    virtual std::string getRole() const = 0;
};