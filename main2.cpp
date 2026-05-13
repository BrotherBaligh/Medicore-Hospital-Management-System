#define _CRT_SECURE_NO_WARNINGS
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <string>
#include <sstream>
#include <ctime>
#include <cctype>

#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "FileHandler.h"
#include "Validator.h"
#include "Exceptions.h"

using namespace std;

Storage<Patient> patients(100);
Storage<Doctor> doctors(100);
Storage<Admin> admins(10);
Storage<Appointment> appointments(200);
Storage<Bill> bills(200);
Storage<Prescription> prescriptions(200);

void saveData() {
    FileHandler::savePatients(patients);
    FileHandler::saveDoctors(doctors);
    FileHandler::saveAppointments(appointments);
    FileHandler::saveBills(bills);
    FileHandler::savePrescriptions(prescriptions);
}

string getTodayDate() {
    time_t now = time(0);
    tm ltm; localtime_s(&ltm, &now);
    char buf[15]; strftime(buf, sizeof(buf), "%d-%m-%Y", &ltm);
    return string(buf);
}

string toLowerStr(string str) {
    string res = "";
    for (char c : str) res += tolower(c);
    return res;
}

int toDateInt(const string& date) {
    if (date.length() != 10) return 0;
    return stoi(date.substr(6, 4) + date.substr(3, 2) + date.substr(0, 2));
}

bool isOverdue(const string& billDate) {
    time_t now = time(0);
    tm ltm; localtime_s(&ltm, &now);
    tm bDate = { 0 };
    bDate.tm_mday = stoi(billDate.substr(0, 2));
    bDate.tm_mon = stoi(billDate.substr(3, 2)) - 1;
    bDate.tm_year = stoi(billDate.substr(6, 4)) - 1900;
    return (difftime(now, mktime(&bDate)) / (60 * 60 * 24)) > 7.0;
}

enum AppState { LOGIN_SCREEN, DASHBOARD };
enum UserRole { NONE, PATIENT, DOCTOR, ADMIN };
enum Action {
    NO_ACTION, LOGIN_SUBMIT, LOGOUT,
    P_BOOK, P_CANCEL, P_VIEW_APPT, P_VIEW_REC, P_VIEW_BILLS, P_PAY, P_TOPUP,
    D_VIEW_TODAY, D_MARK_COMP, D_MARK_NOSHOW, D_WRITE_RX, D_VIEW_HIST,
    A_ADD_DOC, A_REM_DOC, A_VIEW_PATIENTS, A_VIEW_DOCS, A_VIEW_APPTS, A_VIEW_UNPAID, A_DISCHARGE, A_SEC_LOG, A_REPORT
};

sf::Font& getGlobalFont() {
    static sf::Font* font = new sf::Font();
    static bool loaded = false;
    if (!loaded) {
        font->openFromFile("C:/Windows/Fonts/arial.ttf");
        loaded = true;
    }
    return *font;
}

struct UIBox {
    sf::RectangleShape rect;
    sf::Text text{ getGlobalFont() };
    sf::Text labelText{ getGlobalFont() };
    int actionId = NO_ACTION;
    bool active = false;
    bool visible = false;
    bool isPassword = false;
    string value = "";
    string label = "";

    void setup(sf::Font& font, float x, float y, float w, float h, string lbl, bool pass, int act = NO_ACTION) {
        rect.setPosition({ x, y });
        rect.setSize({ w, h });
        rect.setFillColor(sf::Color(40, 40, 60));
        rect.setOutlineColor(sf::Color(22, 199, 154));
        rect.setOutlineThickness(1.f);

        text.setFont(font);
        text.setCharacterSize(18);
        text.setFillColor(sf::Color::White);
        text.setPosition({ x + 10, y + 8 });

        labelText.setFont(font);
        labelText.setCharacterSize(14);
        labelText.setFillColor(sf::Color(150, 150, 150));
        labelText.setString(lbl);
        labelText.setPosition({ x, y - 20 });

        label = lbl;
        isPassword = pass;
        actionId = act;
        visible = true;
        value = "";
    }

    bool contains(sf::Vector2i pos) {
        return visible && rect.getGlobalBounds().contains(sf::Vector2f(pos.x, pos.y));
    }

    void updateDisplay() {
        if (isPassword) text.setString(string(value.length(), '*'));
        else text.setString(value);
        rect.setOutlineThickness(active ? 3.f : 1.f);
    }
};

struct UIButton {
    sf::RectangleShape rect;
    sf::Text text{ getGlobalFont() };
    int actionId = NO_ACTION;
    bool visible = false;

    void setup(sf::Font& font, float x, float y, float w, float h, string lbl, int act) {
        rect.setPosition({ x, y });
        rect.setSize({ w, h });
        rect.setFillColor(sf::Color(22, 199, 154));

        text.setFont(font);
        text.setCharacterSize(18);
        text.setFillColor(sf::Color(26, 26, 46));
        text.setString(lbl);

        sf::FloatRect textRect = text.getLocalBounds();
        text.setOrigin({ textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f });
        text.setPosition({ x + w / 2.0f, y + h / 2.0f });

        actionId = act;
        visible = true;
    }

    bool contains(sf::Vector2i pos) {
        return visible && rect.getGlobalBounds().contains(sf::Vector2f(pos.x, pos.y));
    }
};

AppState appState = LOGIN_SCREEN;
UserRole currentUserRole = NONE;
int currentUserId = 0;
string currentUserName = "";
Action currentAction = NO_ACTION;

string statusMsg = "Welcome to MediCore. Please login.";
string infoDisplay = "";
int loginRoleSelection = 1;

UIButton menuButtons[15];
int menuBtnCount = 0;
UIBox inputs[6];
int inputCount = 0;
UIButton submitBtn;

void clearInputs() { inputCount = 0; submitBtn.visible = false; infoDisplay = ""; }

void setupDashboardMenu(sf::Font& font) {
    menuBtnCount = 0;
    float y = 100;
    float gap = 50;

    if (currentUserRole == PATIENT) {
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Book Appointment", P_BOOK);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Cancel Appointment", P_CANCEL);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "My Appointments", P_VIEW_APPT);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Medical Records", P_VIEW_REC);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "My Bills", P_VIEW_BILLS);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Pay Bill", P_PAY);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Top Up Balance", P_TOPUP);
    }
    else if (currentUserRole == DOCTOR) {
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Today's Appts", D_VIEW_TODAY);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Mark Complete", D_MARK_COMP);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Mark No-Show", D_MARK_NOSHOW);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Write Prescription", D_WRITE_RX);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Patient History", D_VIEW_HIST);
    }
    else if (currentUserRole == ADMIN) {
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Add Doctor", A_ADD_DOC);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Remove Doctor", A_REM_DOC);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "View Patients", A_VIEW_PATIENTS);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "View Doctors", A_VIEW_DOCS);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "View Appointments", A_VIEW_APPTS);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "View Unpaid Bills", A_VIEW_UNPAID);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Discharge Patient", A_DISCHARGE);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Security Log", A_SEC_LOG);
        menuButtons[menuBtnCount++].setup(font, 20, y += gap, 200, 40, "Daily Report", A_REPORT);
    }
    menuButtons[menuBtnCount++].setup(font, 20, 650, 200, 40, "Logout", LOGOUT);
    clearInputs();
}

void triggerActionSetup(sf::Font& font, Action act) {
    clearInputs();
    currentAction = act;
    float startX = 260, startY = 150;

    switch (act) {
    case P_BOOK:
        inputs[inputCount++].setup(font, startX, startY, 200, 40, "Specialization", false);
        inputs[inputCount++].setup(font, startX + 220, startY, 200, 40, "Doctor ID", false);
        inputs[inputCount++].setup(font, startX, startY + 70, 200, 40, "Date (DD-MM-YYYY)", false);
        inputs[inputCount++].setup(font, startX + 220, startY + 70, 200, 40, "Slot (e.g. 09:00)", false);
        submitBtn.setup(font, startX, startY + 140, 200, 40, "Book", P_BOOK);
        infoDisplay = "Check available Doctors in Admin panel or guess 'Cardiology'.\nValid Slots: 09:00, 10:00, 11:00, 12:00, 13:00, 14:00, 15:00, 16:00";
        break;
    case P_CANCEL: case D_MARK_COMP: case D_MARK_NOSHOW: case P_PAY:
        inputs[inputCount++].setup(font, startX, startY, 200, 40, "Enter ID", false);
        submitBtn.setup(font, startX, startY + 70, 200, 40, "Submit", act);
        break;
    case P_TOPUP:
        inputs[inputCount++].setup(font, startX, startY, 200, 40, "Amount (PKR)", false);
        submitBtn.setup(font, startX, startY + 70, 200, 40, "Top Up", act);
        break;
    case D_WRITE_RX:
        inputs[inputCount++].setup(font, startX, startY, 200, 40, "Appointment ID", false);
        inputs[inputCount++].setup(font, startX + 220, startY, 500, 40, "Medicines (Med Dosage;)", false);
        inputs[inputCount++].setup(font, startX, startY + 70, 720, 40, "Notes", false);
        submitBtn.setup(font, startX, startY + 140, 200, 40, "Save Prescription", act);
        break;
    case A_ADD_DOC:
        inputs[inputCount++].setup(font, startX, startY, 200, 40, "Name", false);
        inputs[inputCount++].setup(font, startX + 220, startY, 200, 40, "Specialization", false);
        inputs[inputCount++].setup(font, startX, startY + 70, 200, 40, "Contact (11 Digits)", false);
        inputs[inputCount++].setup(font, startX + 220, startY + 70, 200, 40, "Password", true);
        inputs[inputCount++].setup(font, startX + 440, startY + 70, 150, 40, "Fee", false);
        submitBtn.setup(font, startX, startY + 140, 200, 40, "Add Doctor", act);
        break;
    case A_REM_DOC: case A_DISCHARGE: case D_VIEW_HIST:
        inputs[inputCount++].setup(font, startX, startY, 200, 40, "User ID", false);
        submitBtn.setup(font, startX, startY + 70, 200, 40, "Submit", act);
        break;
    case P_VIEW_APPT: case P_VIEW_REC: case P_VIEW_BILLS: case D_VIEW_TODAY:
    case A_VIEW_PATIENTS: case A_VIEW_DOCS: case A_VIEW_APPTS: case A_VIEW_UNPAID: case A_SEC_LOG: case A_REPORT:
        submitBtn.setup(font, startX, startY, 200, 40, "Refresh / Load", act);
        break;
    }
}

void executeBusinessLogic() {
    stringstream ss;
    try {
        if (currentAction == P_BOOK) {
            string spec = toLowerStr(inputs[0].value);
            int dId = stoi(inputs[1].value);
            string date = inputs[2].value;
            string slot = inputs[3].value;

            if (!Validator::isValidDate(date)) throw InvalidInputException("Invalid Date format.");
            if (!Validator::isValidTimeSlot(slot)) throw InvalidInputException("Invalid Time Slot.");

            Doctor* doc = nullptr;
            for (int i = 0; i < doctors.size(); i++) if (doctors.get(i)->getId() == dId) doc = doctors.get(i);
            if (!doc) throw InvalidInputException("Doctor ID not found.");

            for (int i = 0; i < appointments.size(); i++) {
                Appointment* a = appointments.get(i);
                if (a->getDoctorId() == dId && a->getDate() == date && a->getTimeSlot() == slot && a->getStatus().find("cancelled") == string::npos)
                    throw SlotUnavailableException();
            }

            int newApptId = appointments.size() > 0 ? appointments.get(appointments.size() - 1)->getId() + 1 : 1;
            appointments.add(Appointment(newApptId, currentUserId, dId, date, slot, "pending"));

            int newBillId = bills.size() > 0 ? bills.get(bills.size() - 1)->getId() + 1 : 1;
            bills.add(Bill(newBillId, currentUserId, newApptId, doc->getFee(), "unpaid", getTodayDate()));

            saveData();
            statusMsg = "Appointment Booked! Unpaid bill generated.";
        }
        else if (currentAction == P_CANCEL) {
            int aId = stoi(inputs[0].value); bool found = false;
            for (int i = 0; i < appointments.size(); i++) {
                Appointment* a = appointments.get(i);
                if (a->getId() == aId && a->getPatientId() == currentUserId && a->getStatus().find("pending") != string::npos) {
                    a->setStatus("cancelled");
                    for (int j = 0; j < bills.size(); j++) {
                        if (bills.get(j)->getAppointmentId() == aId) {
                            if (bills.get(j)->getStatus().find("paid") != string::npos) {
                                for (int k = 0; k < patients.size(); k++)
                                    if (patients.get(k)->getId() == currentUserId) *(patients.get(k)) += bills.get(j)->getAmount();
                            }
                            bills.get(j)->setStatus("cancelled"); break;
                        }
                    }
                    saveData(); statusMsg = "Appointment Cancelled."; found = true; break;
                }
            }
            if (!found) statusMsg = "Error: Invalid or non-pending Appointment ID.";
        }
        else if (currentAction == P_VIEW_APPT) {
            ss << "--- My Appointments ---\n";
            for (int i = 0; i < appointments.size(); i++) {
                if (appointments.get(i)->getPatientId() == currentUserId) ss << *(appointments.get(i)) << "\n";
            }
            infoDisplay = ss.str();
        }
        else if (currentAction == P_VIEW_REC) {
            ss << "--- Medical Records ---\n";
            for (int i = 0; i < prescriptions.size(); i++) {
                if (prescriptions.get(i)->getPatientId() == currentUserId) ss << *(prescriptions.get(i)) << "\n---\n";
            }
            infoDisplay = ss.str();
        }
        else if (currentAction == P_VIEW_BILLS) {
            double total = 0;
            for (int i = 0; i < bills.size(); i++) {
                if (bills.get(i)->getPatientId() == currentUserId) {
                    ss << *(bills.get(i)) << "\n";
                    if (bills.get(i)->getStatus().find("unpaid") != string::npos) total += bills.get(i)->getAmount();
                }
            }
            ss << "\nTotal Unpaid: PKR " << total;
            infoDisplay = ss.str();
        }
        else if (currentAction == P_TOPUP) {
            double amt = stod(inputs[0].value);
            if (amt > 0) {
                for (int i = 0; i < patients.size(); i++) {
                    if (patients.get(i)->getId() == currentUserId) {
                        *(patients.get(i)) += amt; saveData();
                        statusMsg = "Balance Updated: " + to_string(patients.get(i)->getBalance());
                    }
                }
            }
        }
        else if (currentAction == A_ADD_DOC) {
            string name = inputs[0].value, spec = inputs[1].value, contact = inputs[2].value, pass = inputs[3].value;
            double fee = stod(inputs[4].value);
            if (!Validator::isValidContact(contact) || !Validator::isValidPassword(pass) || fee <= 0) throw InvalidInputException("Validation failed.");
            int nId = doctors.size() > 0 ? doctors.get(doctors.size() - 1)->getId() + 1 : 1;
            doctors.add(Doctor(nId, name, spec, contact, pass, fee)); saveData();
            statusMsg = "Doctor Added! ID: " + to_string(nId);
        }
        else if (currentAction == A_VIEW_PATIENTS) {
            for (int i = 0; i < patients.size(); i++) ss << *(patients.get(i)) << "\n";
            infoDisplay = ss.str();
        }
        else if (currentAction == A_VIEW_DOCS) {
            for (int i = 0; i < doctors.size(); i++) ss << *(doctors.get(i)) << "\n";
            infoDisplay = ss.str();
        }
        else if (currentAction == A_REPORT) {
            ss << "--- Daily Report (" << getTodayDate() << ") ---\n";
            double rev = 0; int p = 0, c = 0, n = 0, can = 0;
            for (int i = 0; i < bills.size(); i++)
                if (bills.get(i)->getDate() == getTodayDate() && bills.get(i)->getStatus().find("paid") != string::npos) rev += bills.get(i)->getAmount();
            for (int i = 0; i < appointments.size(); i++) {
                if (appointments.get(i)->getDate() == getTodayDate()) {
                    string st = appointments.get(i)->getStatus();
                    if (st.find("pending") != string::npos) p++;
                    else if (st.find("completed") != string::npos) c++;
                    else if (st.find("no-show") != string::npos) n++;
                    else if (st.find("cancelled") != string::npos) can++;
                }
            }
            ss << "Appts: " << (p + c + n + can) << " (Pending: " << p << " Comp: " << c << " NoShow: " << n << " Cancel: " << can << ")\n";
            ss << "Revenue: PKR " << rev;
            infoDisplay = ss.str();
        }
        else if (currentAction == P_PAY) {
            int bId = stoi(inputs[0].value);
            bool found = false;
            for (int i = 0; i < bills.size(); i++) {
                Bill* b = bills.get(i);
                if (b->getId() == bId && b->getPatientId() == currentUserId && b->getStatus().find("unpaid") != string::npos) {
                    for (int j = 0; j < patients.size(); j++) {
                        if (patients.get(j)->getId() == currentUserId) {
                            if (patients.get(j)->getBalance() >= b->getAmount()) {
                                *(patients.get(j)) -= b->getAmount();
                                b->setStatus("paid");
                                saveData();
                                statusMsg = "Bill paid successfully!";
                            }
                            else {
                                statusMsg = "Insufficient Funds!";
                            }
                            found = true; break;
                        }
                    }
                }
            }
            if (!found) statusMsg = "Invalid Bill ID or Bill is not unpaid.";
        }
        else if (currentAction == D_VIEW_TODAY) {
            ss << "--- Today's Appointments (" << getTodayDate() << ") ---\n";
            bool found = false;
            for (int i = 0; i < appointments.size(); i++) {
                Appointment* a = appointments.get(i);
                if (a->getDoctorId() == currentUserId && a->getDate() == getTodayDate()) {
                    ss << *a << "\n"; found = true;
                }
            }
            if (!found) ss << "No appointments scheduled for today.";
            infoDisplay = ss.str();
        }
        else if (currentAction == D_MARK_COMP || currentAction == D_MARK_NOSHOW) {
            int aId = stoi(inputs[0].value);
            bool found = false;
            for (int i = 0; i < appointments.size(); i++) {
                Appointment* a = appointments.get(i);
                if (a->getId() == aId && a->getDoctorId() == currentUserId && a->getStatus().find("pending") != string::npos && a->getDate() == getTodayDate()) {
                    if (currentAction == D_MARK_COMP) {
                        a->setStatus("completed");
                        statusMsg = "Appointment marked as completed.";
                    } else {
                        a->setStatus("no-show");
                        for (int j = 0; j < bills.size(); j++) {
                            if (bills.get(j)->getAppointmentId() == aId) bills.get(j)->setStatus("cancelled");
                        }
                        statusMsg = "Appointment marked as no-show.";
                    }
                    saveData(); found = true; break;
                }
            }
            if (!found) statusMsg = "Invalid ID or appointment is not pending for today.";
        }
        else if (currentAction == D_WRITE_RX) {
            int aId = stoi(inputs[0].value);
            string meds = inputs[1].value, notes = inputs[2].value;
            bool valid = false; int pId = 0;
            
            for (int i = 0; i < appointments.size(); i++) {
                if (appointments.get(i)->getId() == aId && appointments.get(i)->getDoctorId() == currentUserId && appointments.get(i)->getStatus().find("completed") != string::npos) {
                    valid = true; pId = appointments.get(i)->getPatientId(); break;
                }
            }
            if (!valid) { statusMsg = "Appt ID is invalid or not marked completed."; }
            else {
                bool exists = false;
                for (int i = 0; i < prescriptions.size(); i++) {
                    if (prescriptions.get(i)->getAppointmentId() == aId) exists = true;
                }
                if (exists) statusMsg = "Prescription already exists for this Appt.";
                else {
                    int nId = prescriptions.size() > 0 ? prescriptions.get(prescriptions.size() - 1)->getId() + 1 : 1;
                    prescriptions.add(Prescription(nId, aId, pId, currentUserId, getTodayDate(), meds, notes));
                    saveData(); statusMsg = "Prescription saved.";
                }
            }
        }
        else if (currentAction == D_VIEW_HIST) {
            int pId = stoi(inputs[0].value);
            bool authorized = false;
            for (int i = 0; i < appointments.size(); i++) {
                if (appointments.get(i)->getPatientId() == pId && appointments.get(i)->getDoctorId() == currentUserId && appointments.get(i)->getStatus().find("completed") != string::npos) {
                    authorized = true; break;
                }
            }
            if (!authorized) { statusMsg = "Access denied. Not your patient."; }
            else {
                ss << "--- History for Patient ID " << pId << " ---\n";
                for (int i = 0; i < prescriptions.size(); i++) {
                    if (prescriptions.get(i)->getPatientId() == pId && prescriptions.get(i)->getDoctorId() == currentUserId) {
                        ss << *(prescriptions.get(i)) << "\n---\n";
                    }
                }
                infoDisplay = ss.str();
            }
        }
        else if (currentAction == D_VIEW_TODAY) {
            ss << "--- Today's Appointments (" << getTodayDate() << ") ---\n";
            bool found = false;
            for (int i = 0; i < appointments.size(); i++) {
                Appointment* a = appointments.get(i);
                if (a->getDoctorId() == currentUserId && a->getDate() == getTodayDate()) {
                    ss << *a << "\n"; found = true;
                }
            }
            if (!found) ss << "No appointments scheduled for today.";
            infoDisplay = ss.str();
        }
        else if (currentAction == D_MARK_COMP || currentAction == D_MARK_NOSHOW) {
            int aId = stoi(inputs[0].value);
            bool found = false;
            for (int i = 0; i < appointments.size(); i++) {
                Appointment* a = appointments.get(i);
                if (a->getId() == aId && a->getDoctorId() == currentUserId && a->getStatus().find("pending") != string::npos && a->getDate() == getTodayDate()) {
                    if (currentAction == D_MARK_COMP) {
                        a->setStatus("completed");
                        statusMsg = "Appointment marked as completed.";
                    }
                    else {
                        a->setStatus("no-show");
                        for (int j = 0; j < bills.size(); j++) {
                            if (bills.get(j)->getAppointmentId() == aId) bills.get(j)->setStatus("cancelled");
                        }
                        statusMsg = "Appointment marked as no-show.";
                    }
                    saveData(); found = true; break;
                }
            }
            if (!found) statusMsg = "Invalid ID or appointment is not pending for today.";
        }
        else if (currentAction == D_WRITE_RX) {
            int aId = stoi(inputs[0].value);
            string meds = inputs[1].value, notes = inputs[2].value;
            bool valid = false; int pId = 0;

            for (int i = 0; i < appointments.size(); i++) {
                if (appointments.get(i)->getId() == aId && appointments.get(i)->getDoctorId() == currentUserId && appointments.get(i)->getStatus().find("completed") != string::npos) {
                    valid = true; pId = appointments.get(i)->getPatientId(); break;
                }
            }
            if (!valid) { statusMsg = "Appt ID is invalid or not marked completed."; }
            else {
                bool exists = false;
                for (int i = 0; i < prescriptions.size(); i++) {
                    if (prescriptions.get(i)->getAppointmentId() == aId) exists = true;
                }
                if (exists) statusMsg = "Prescription already exists for this Appt.";
                else {
                    int nId = prescriptions.size() > 0 ? prescriptions.get(prescriptions.size() - 1)->getId() + 1 : 1;
                    prescriptions.add(Prescription(nId, aId, pId, currentUserId, getTodayDate(), meds, notes));
                    saveData(); statusMsg = "Prescription saved.";
                }
            }
        }
        else if (currentAction == D_VIEW_HIST) {
            int pId = stoi(inputs[0].value);
            bool authorized = false;
            for (int i = 0; i < appointments.size(); i++) {
                if (appointments.get(i)->getPatientId() == pId && appointments.get(i)->getDoctorId() == currentUserId && appointments.get(i)->getStatus().find("completed") != string::npos) {
                    authorized = true; break;
                }
            }
            if (!authorized) { statusMsg = "Access denied. Not your patient."; }
            else {
                ss << "--- History for Patient ID " << pId << " ---\n";
                for (int i = 0; i < prescriptions.size(); i++) {
                    if (prescriptions.get(i)->getPatientId() == pId && prescriptions.get(i)->getDoctorId() == currentUserId) {
                        ss << *(prescriptions.get(i)) << "\n---\n";
                    }
                }
                infoDisplay = ss.str();
            }
        }
        else if (currentAction == A_REM_DOC) {
            int dId = stoi(inputs[0].value);
            bool hasPending = false;
            for (int i = 0; i < appointments.size(); i++) {
                if (appointments.get(i)->getDoctorId() == dId && appointments.get(i)->getStatus().find("pending") != string::npos) {
                    hasPending = true; break;
                }
            }
            if (hasPending) { statusMsg = "Cannot remove doctor with pending appointments."; }
            else {
                bool found = false;
                for (int i = 0; i < doctors.size(); i++) {
                    if (doctors.get(i)->getId() == dId) {
                        doctors.removeByIndex(i); saveData();
                        statusMsg = "Doctor removed successfully.";
                        found = true; break;
                    }
                }
                if (!found) statusMsg = "Doctor ID not found.";
            }
        }
        else if (currentAction == A_VIEW_APPTS) {
            Storage<Appointment> temp = appointments;
            for (int i = 0; i < temp.size() - 1; i++) {
                for (int j = 0; j < temp.size() - i - 1; j++) {
                    if (toDateInt(temp.get(j)->getDate()) < toDateInt(temp.get(j + 1)->getDate())) {
                        Appointment swap = *(temp.get(j));
                        *(temp.get(j)) = *(temp.get(j + 1));
                        *(temp.get(j + 1)) = swap;
                    }
                }
            }
            for (int i = 0; i < temp.size(); i++) ss << *(temp.get(i)) << "\n";
            infoDisplay = ss.str();
        }
        else if (currentAction == A_VIEW_UNPAID) {
            ss << "--- Unpaid Bills ---\n";
            for (int i = 0; i < bills.size(); i++) {
                if (bills.get(i)->getStatus().find("unpaid") != string::npos) {
                    ss << *(bills.get(i));
                    if (isOverdue(bills.get(i)->getDate())) ss << " [OVERDUE]";
                    ss << "\n";
                }
            }
            infoDisplay = ss.str();
        }
        else if (currentAction == A_DISCHARGE) {
            int pId = stoi(inputs[0].value);
            bool cantDischarge = false;
            for (int i = 0; i < bills.size(); i++) {
                if (bills.get(i)->getPatientId() == pId && bills.get(i)->getStatus().find("unpaid") != string::npos) {
                    statusMsg = "Patient has unpaid bills."; cantDischarge = true; break;
                }
            }
            for (int i = 0; i < appointments.size(); i++) {
                if (appointments.get(i)->getPatientId() == pId && appointments.get(i)->getStatus().find("pending") != string::npos) {
                    statusMsg = "Patient has pending appointments."; cantDischarge = true; break;
                }
            }
            if (!cantDischarge) {
                FileHandler::dischargePatient(pId, patients, appointments, prescriptions, bills);
                saveData(); statusMsg = "Patient discharged and data archived.";
            }
        }
        else if (currentAction == A_SEC_LOG) {
            std::ifstream file("security_log.txt");
            if (!file) { infoDisplay = "No security events logged."; }
            else {
                string line;
                while (getline(file, line)) ss << line << "\n";
                infoDisplay = ss.str();
            }
        }
    }
    catch (HospitalException& e) { statusMsg = string("ERROR: ") + e.what(); }
    catch (...) { statusMsg = "ERROR: Invalid Input Data Types."; }
}

int main() {
    FileHandler::loadPatients(patients);
    FileHandler::loadDoctors(doctors);
    FileHandler::loadAdmins(admins);
    FileHandler::loadAppointments(appointments);
    FileHandler::loadBills(bills);
    FileHandler::loadPrescriptions(prescriptions);

    sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "MediCore Hospital System (SFML 3.0)");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) return -1;

    UIButton roleBtns[3];
    roleBtns[0].setup(font, 440, 200, 120, 40, "Patient", 1);
    roleBtns[1].setup(font, 570, 200, 120, 40, "Doctor", 2);
    roleBtns[2].setup(font, 700, 200, 120, 40, "Admin", 3);

    UIBox loginInputs[2];
    loginInputs[0].setup(font, 440, 280, 380, 40, "User ID", false);
    loginInputs[1].setup(font, 440, 360, 380, 40, "Password", true);
    UIButton loginSubmit;
    loginSubmit.setup(font, 440, 440, 380, 40, "Login", LOGIN_SUBMIT);

    sf::Text titleText(font, "MediCore Hospital Management", 32);
    titleText.setFillColor(sf::Color(22, 199, 154));
    titleText.setPosition({ 420, 50 });

    sf::Text statusText(font, statusMsg, 16);
    statusText.setFillColor(sf::Color(200, 50, 50));
    statusText.setPosition({ 20, 680 });

    sf::Text infoDisplayText(font, "", 16);
    infoDisplayText.setFillColor(sf::Color::White);
    infoDisplayText.setPosition({ 260, 350 });

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    sf::Vector2i mPos = mouse->position;

                    if (appState == LOGIN_SCREEN) {
                        for (int i = 0; i < 3; i++) {
                            if (roleBtns[i].contains(mPos)) loginRoleSelection = roleBtns[i].actionId;
                        }
                        for (int i = 0; i < 2; i++) {
                            loginInputs[i].active = loginInputs[i].contains(mPos);
                        }
                        if (loginSubmit.contains(mPos)) {
                            int id = loginInputs[0].value.empty() ? 0 : stoi(loginInputs[0].value);
                            string pass = loginInputs[1].value;
                            bool success = false;

                            if (loginRoleSelection == 1) {
                                for (int i = 0; i < patients.size(); i++) {
                                    if (patients.get(i)->getId() == id && patients.get(i)->getPassword() == pass) {
                                        currentUserRole = PATIENT; currentUserId = id; currentUserName = patients.get(i)->getName();
                                        success = true; break;
                                    }
                                }
                            }
                            else if (loginRoleSelection == 2) {
                                for (int i = 0; i < doctors.size(); i++) {
                                    if (doctors.get(i)->getId() == id && doctors.get(i)->getPassword() == pass) {
                                        currentUserRole = DOCTOR; currentUserId = id; currentUserName = doctors.get(i)->getName();
                                        success = true; break;
                                    }
                                }
                            }
                            else if (loginRoleSelection == 3) {
                                for (int i = 0; i < admins.size(); i++) {
                                    if (admins.get(i)->getId() == id && admins.get(i)->getPassword() == pass) {
                                        currentUserRole = ADMIN; currentUserId = id; currentUserName = admins.get(i)->getName();
                                        success = true; break;
                                    }
                                }
                            }

                            if (success) {
                                appState = DASHBOARD;
                                setupDashboardMenu(font);
                                statusMsg = "Logged in successfully as " + currentUserName;
                                loginInputs[0].value = ""; loginInputs[1].value = "";
                            }
                            else {
                                statusMsg = "Invalid Credentials!";
                                FileHandler::logSecurityEvent("User", id, "FAILED");
                            }
                        }
                    }
                    else if (appState == DASHBOARD) {
                        for (int i = 0; i < menuBtnCount; i++) {
                            if (menuButtons[i].contains(mPos)) {
                                if (menuButtons[i].actionId == LOGOUT) {
                                    appState = LOGIN_SCREEN; currentUserRole = NONE;
                                    statusMsg = "Logged out successfully.";
                                }
                                else {
                                    triggerActionSetup(font, (Action)menuButtons[i].actionId);
                                    statusMsg = "Ready.";
                                }
                            }
                        }
                        for (int i = 0; i < inputCount; i++) {
                            inputs[i].active = inputs[i].contains(mPos);
                        }
                        if (submitBtn.contains(mPos)) {
                            executeBusinessLogic();
                        }
                    }
                }
            }

            if (const auto* text = event->getIf<sf::Event::TextEntered>()) {
                uint32_t unicode = text->unicode;
                UIBox* activeArr = (appState == LOGIN_SCREEN) ? loginInputs : inputs;
                int activeCount = (appState == LOGIN_SCREEN) ? 2 : inputCount;

                for (int i = 0; i < activeCount; i++) {
                    if (activeArr[i].active) {
                        if (unicode == '\b' && !activeArr[i].value.empty()) activeArr[i].value.pop_back();
                        else if (unicode >= 32 && unicode < 128) activeArr[i].value += static_cast<char>(unicode);
                        activeArr[i].updateDisplay();
                    }
                }
            }
        }

        window.clear(sf::Color(26, 26, 46));

        if (appState == LOGIN_SCREEN) {
            titleText.setPosition({ 400, 50 });
            window.draw(titleText);
            for (int i = 0; i < 3; i++) {
                roleBtns[i].rect.setFillColor(loginRoleSelection == roleBtns[i].actionId ? sf::Color(22, 199, 154) : sf::Color(100, 100, 100));
                window.draw(roleBtns[i].rect); window.draw(roleBtns[i].text);
            }
            for (int i = 0; i < 2; i++) {
                loginInputs[i].updateDisplay();
                window.draw(loginInputs[i].rect); window.draw(loginInputs[i].text); window.draw(loginInputs[i].labelText);
            }
            window.draw(loginSubmit.rect); window.draw(loginSubmit.text);
        }
        else if (appState == DASHBOARD) {
            titleText.setPosition({ 20, 20 });
            window.draw(titleText);

            if (currentUserRole == PATIENT) {
                double currentBal = 0;
                for (int i = 0; i < patients.size(); i++) {
                    if (patients.get(i)->getId() == currentUserId) {
                        currentBal = patients.get(i)->getBalance();
                        break;
                    }
                }

                stringstream bs;
                bs << "Balance: PKR " << currentBal;

                sf::Text balText(getGlobalFont());
                balText.setString(bs.str());
                balText.setCharacterSize(20);
                balText.setFillColor(sf::Color(22, 199, 154));
                balText.setPosition({ 1020, 30 });
                window.draw(balText);
            }

            for (int i = 0; i < menuBtnCount; i++) {
                window.draw(menuButtons[i].rect); window.draw(menuButtons[i].text);
            }

            for (int i = 0; i < inputCount; i++) {
                inputs[i].updateDisplay();
                window.draw(inputs[i].rect); window.draw(inputs[i].text); window.draw(inputs[i].labelText);
            }
            if (submitBtn.visible) {
                window.draw(submitBtn.rect); window.draw(submitBtn.text);
            }

            infoDisplayText.setString(infoDisplay);
            window.draw(infoDisplayText);
        }

        statusText.setString(statusMsg);
        window.draw(statusText);

        window.display();
    }

    saveData();
}