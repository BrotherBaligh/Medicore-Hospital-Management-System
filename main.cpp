//#define _CRT_SECURE_NO_WARNINGS
//#include <iostream>
//#include <string>
//#include <ctime>
//#include <cctype>
//#include "Storage.h"
//#include "Patient.h"
//#include "Doctor.h"
//#include "Admin.h"
//#include "Appointment.h"
//#include "Bill.h"
//#include "Prescription.h"
//#include "FileHandler.h"
//#include "Validator.h"
//#include "Exceptions.h"
//
//using namespace std;
//
//// --- GLOBAL STORAGE ---
//Storage<Patient> patients(100);
//Storage<Doctor> doctors(100);
//Storage<Admin> admins(10);
//Storage<Appointment> appointments(200);
//Storage<Bill> bills(200);
//Storage<Prescription> prescriptions(200);
//
//// --- UTILITY FUNCTIONS ---
//void saveData() {
//    FileHandler::savePatients(patients);
//    FileHandler::saveDoctors(doctors);
//    FileHandler::saveAppointments(appointments);
//    FileHandler::saveBills(bills);
//    FileHandler::savePrescriptions(prescriptions);
//}
//
//string getTodayDate() {
//    time_t now = time(0);
//    tm* ltm = localtime(&now);
//    char buf[15];
//    strftime(buf, sizeof(buf), "%d-%m-%Y", ltm);
//    return string(buf);
//}
//
//string toLowerStr(string str) {
//    string res = "";
//    for (char c : str) res += tolower(c);
//    return res;
//}
//
//// Helper to convert DD-MM-YYYY to an integer YYYYMMDD for easy sorting/comparison
//int toDateInt(const string& date) {
//    if (date.length() != 10) return 0;
//    string y = date.substr(6, 4);
//    string m = date.substr(3, 2);
//    string d = date.substr(0, 2);
//    return stoi(y + m + d);
//}
//
//// Helper to check if a bill is more than 7 days old
//bool isOverdue(const string& billDate) {
//    time_t now = time(0);
//    tm ltm;
//    localtime_s(&ltm, &now); // Or localtime(&now) if using the #define fix
//
//    // Convert bill date string to tm struct
//    tm bDate = { 0 };
//    bDate.tm_mday = stoi(billDate.substr(0, 2));
//    bDate.tm_mon = stoi(billDate.substr(3, 2)) - 1;
//    bDate.tm_year = stoi(billDate.substr(6, 4)) - 1900;
//
//    time_t billTime = mktime(&bDate);
//    double diffDays = difftime(now, billTime) / (60 * 60 * 24);
//
//    return diffDays > 7.0;
//}
//
//// --- MENUS ---
//void patientMenu(Patient* p) {
//    int choice;
//    do {
//        cout << "\nWelcome, " << p->getName() << "\nBalance: PKR " << p->getBalance() << "\n";
//        cout << "1. Book Appointment\n2. Cancel Appointment\n3. View My Appointments\n4. View My Medical Records\n5. View My Bills\n6. Pay Bill\n7. Top Up Balance\n8. Logout\nChoice: ";
//        cin >> choice;
//
//        if (choice == 1) { // Book Appointment
//            string spec, date, slot;
//            cout << "Enter specialization to search: "; cin >> spec;
//            spec = toLowerStr(spec);
//
//            bool foundDr = false;
//            for (int i = 0; i < doctors.size(); i++) {
//                if (toLowerStr(doctors.get(i)->getSpecialization()) == spec) {
//                    cout << *(doctors.get(i)) << "\n";
//                    foundDr = true;
//                }
//            }
//            if (!foundDr) { cout << "No doctors available.\n"; continue; }
//
//            int dId; cout << "Enter Doctor ID: "; cin >> dId;
//            Doctor* doc = nullptr;
//            for (int i = 0; i < doctors.size(); i++) {
//                if (doctors.get(i)->getId() == dId) doc = doctors.get(i);
//            }
//            if (!doc) { cout << "Doctor not found.\n"; continue; }
//
//            cout << "Enter date (DD-MM-YYYY): "; cin >> date;
//            if (!Validator::isValidDate(date)) { cout << "Invalid date format.\n"; continue; }
//
//            cout << "Available Slots (09:00, 10:00, 11:00, 12:00, 13:00, 14:00, 15:00, 16:00)\n";
//            cout << "Enter time slot: "; cin >> slot;
//            if (!Validator::isValidTimeSlot(slot)) { cout << "Invalid slot.\n"; continue; }
//
//            // Conflict Check
//            bool conflict = false;
//            for (int i = 0; i < appointments.size(); i++) {
//                Appointment* a = appointments.get(i);
//                if (a->getDoctorId() == dId && a->getDate() == date && a->getTimeSlot() == slot && a->getStatus() != "cancelled") {
//                    conflict = true; break;
//                }
//            }
//            if (conflict) { cout << "Slot Unavailable Exception: Time slot already booked.\n"; continue; }
//
//            try {
//                // REMOVED THE AUTO-DEDUCTION LINE HERE
//
//                int newApptId = appointments.size() > 0 ? appointments.get(appointments.size() - 1)->getId() + 1 : 1;
//                appointments.add(Appointment(newApptId, p->getId(), dId, date, slot, "pending"));
//
//                int newBillId = bills.size() > 0 ? bills.get(bills.size() - 1)->getId() + 1 : 1;
//                bills.add(Bill(newBillId, p->getId(), newApptId, doc->getFee(), "unpaid", getTodayDate()));
//
//                saveData();
//                cout << "Appointment booked successfully! An unpaid bill of PKR " << doc->getFee() << " has been generated.\n";
//                cout << "Please pay this bill using the 'Pay Bill' option before your appointment.\n";
//            }
//            catch (HospitalException& e) { cout << e.what() << "\n"; }
//
//        }
//        else if (choice == 2) { // Cancel Appointment
//            int aId;
//            cout << "Enter Appointment ID to cancel: ";
//            cin >> aId;
//
//            bool found = false;
//            for (int i = 0; i < appointments.size(); i++) {
//                Appointment* a = appointments.get(i);
//
//                if (a->getId() == aId && a->getPatientId() == p->getId() && a->getStatus() == "pending") {
//                    a->setStatus("cancelled");
//
//                    // Find the associated bill to handle it correctly
//                    for (int j = 0; j < bills.size(); j++) {
//                        Bill* b = bills.get(j);
//                        if (b->getAppointmentId() == aId) {
//                            if (b->getStatus() == "paid") {
//                                // Only refund the money if they actually paid the bill!
//                                *p += b->getAmount();
//                                cout << "Appointment cancelled. PKR " << b->getAmount() << " has been refunded to your balance.\n";
//                            }
//                            else {
//                                cout << "Appointment cancelled. The unpaid bill has been voided.\n";
//                            }
//                            b->setStatus("cancelled");
//                            break;
//                        }
//                    }
//                    saveData();
//                    found = true;
//                    break;
//                }
//            }
//            if (!found) cout << "Invalid Appointment ID or appointment is not pending.\n";
//        }
//        else if (choice == 3) { // View Appointments
//            cout << "--- My Appointments ---\n";
//            for (int i = 0; i < appointments.size(); i++) {
//                if (appointments.get(i)->getPatientId() == p->getId()) {
//                    cout << *(appointments.get(i)) << "\n";
//                }
//            }
//        }
//        else if (choice == 4) { // View My Medical Records
//            cout << "--- My Medical Records (Prescriptions) ---\n";
//            bool found = false;
//
//            // Loop through prescriptions and find ones matching this patient's ID
//            for (int i = 0; i < prescriptions.size(); i++) {
//                Prescription* rx = prescriptions.get(i);
//                if (rx->getPatientId() == p->getId()) {
//                    cout << *rx << "\n-----------------------\n";
//                    found = true;
//                }
//            }
//            if (!found) cout << "No medical records found.\n";
//        }
//        else if (choice == 5) { // View Bills
//            cout << "--- My Bills ---\n";
//            double totalOwed = 0;
//            for (int i = 0; i < bills.size(); i++) {
//                if (bills.get(i)->getPatientId() == p->getId()) {
//                    cout << *(bills.get(i)) << "\n";
//                    if (bills.get(i)->getStatus() == "unpaid") totalOwed += bills.get(i)->getAmount();
//                }
//            }
//            cout << "Total Unpaid: PKR " << totalOwed << "\n";
//        }
//        else if (choice == 6) { // Pay Bill
//            int bId; cout << "Enter Bill ID to pay: "; cin >> bId;
//            for (int i = 0; i < bills.size(); i++) {
//                Bill* b = bills.get(i);
//                if (b->getId() == bId && b->getPatientId() == p->getId() && b->getStatus() == "unpaid") {
//                    if (p->getBalance() >= b->getAmount()) {
//                        *p -= b->getAmount();
//                        b->setStatus("paid");
//                        saveData();
//                        cout << "Bill paid! Remaining balance: PKR " << p->getBalance() << "\n";
//                    }
//                    else { cout << "Insufficient Funds.\n"; }
//                }
//            }
//        }
//        else if (choice == 7) { // Top Up
//            double amt; cout << "Enter amount: "; cin >> amt;
//            if (amt > 0) {
//                *p += amt;
//                saveData();
//                cout << "Balance updated: PKR " << p->getBalance() << "\n";
//            }
//        }
//    } while (choice != 8);
//}
//
//void doctorMenu(Doctor* d) {
//    int choice;
//    string today = getTodayDate();
//    do {
//        cout << "\nWelcome, Dr. " << d->getName() << " | Specialization: " << d->getSpecialization() << "\n";
//        cout << "===============================================\n";
//        cout << "1. View Today's Appointments\n2. Mark Appointment Complete\n3. Mark Appointment No-Show\n4. Write Prescription\n5. View Patient Medical History\n6. Logout\nChoice: ";
//        cin >> choice;
//
//        if (choice == 1 || choice == 2 || choice == 3) {
//            cout << "--- Today's Appointments (" << today << ") ---\n";
//            bool found = false;
//            for (int i = 0; i < appointments.size(); i++) {
//                Appointment* a = appointments.get(i);
//                if (a->getDoctorId() == d->getId() && a->getDate() == today) {
//                    cout << *a << "\n";
//                    found = true;
//                }
//            }
//            if (!found) { cout << "No appointments scheduled for today.\n"; continue; }
//
//            if (choice == 2 || choice == 3) {
//                int aId; cout << "Enter Appt ID: "; cin >> aId;
//                bool apptFound = false;
//                for (int i = 0; i < appointments.size(); i++) {
//                    Appointment* a = appointments.get(i);
//                    if (a->getId() == aId && a->getDoctorId() == d->getId() && a->getStatus() == "pending" && a->getDate() == today) {
//                        if (choice == 2) {
//                            a->setStatus("completed");
//                            cout << "Appointment marked as completed.\n";
//                        }
//                        else if (choice == 3) {
//                            a->setStatus("no-show");
//                            // Update corresponding bill
//                            for (int j = 0; j < bills.size(); j++) {
//                                if (bills.get(j)->getAppointmentId() == aId) bills.get(j)->setStatus("cancelled");
//                            }
//                            cout << "Appointment marked as no-show.\n";
//                        }
//                        saveData();
//                        apptFound = true; break;
//                    }
//                }
//                if (!apptFound) cout << "Invalid ID or appointment not pending for today.\n";
//            }
//        }
//        else if (choice == 4) {
//            int aId; cout << "Enter Appt ID: "; cin >> aId;
//            // Verify appointment is completed
//            bool isValid = false; int patientId = 0;
//            for (int i = 0; i < appointments.size(); i++) {
//                if (appointments.get(i)->getId() == aId && appointments.get(i)->getDoctorId() == d->getId() && appointments.get(i)->getStatus() == "completed") {
//                    isValid = true; patientId = appointments.get(i)->getPatientId(); break;
//                }
//            }
//            if (!isValid) { cout << "Invalid Appointment ID or not completed.\n"; continue; }
//
//            // Check if Rx already exists
//            bool rxExists = false;
//            for (int i = 0; i < prescriptions.size(); i++) {
//                if (prescriptions.get(i)->getAppointmentId() == aId) { rxExists = true; break; }
//            }
//            if (rxExists) { cout << "Prescription already written for this appointment.\n"; continue; }
//
//            string meds, notes;
//            cout << "Enter Medicines (Medicine Dosage;): "; cin.ignore(); getline(cin, meds);
//            if (meds.length() > 499) meds = meds.substr(0, 499); // Truncate
//
//            cout << "Enter Notes (max 300 chars): "; getline(cin, notes);
//            if (notes.length() > 299) notes = notes.substr(0, 299); // Truncate
//
//            int newRxId = prescriptions.size() > 0 ? prescriptions.get(prescriptions.size() - 1)->getId() + 1 : 1;
//            prescriptions.add(Prescription(newRxId, aId, patientId, d->getId(), today, meds, notes));
//            saveData();
//            cout << "Prescription saved.\n";
//
//        }
//        else if (choice == 5) { // View Patient History
//            int pId; cout << "Enter Patient ID: "; cin >> pId;
//            bool hasCompleted = false;
//            for (int i = 0; i < appointments.size(); i++) {
//                if (appointments.get(i)->getPatientId() == pId && appointments.get(i)->getDoctorId() == d->getId() && appointments.get(i)->getStatus() == "completed") {
//                    hasCompleted = true; break;
//                }
//            }
//            if (!hasCompleted) {
//                cout << "Access denied. You can only view records of your own patients.\n";
//            }
//            else {
//                cout << "--- Medical History for Patient " << pId << " ---\n";
//                // Manual Sort Array (Descending)
//                Storage<Prescription> temp(prescriptions.size());
//                for (int i = 0; i < prescriptions.size(); i++) {
//                    if (prescriptions.get(i)->getPatientId() == pId && prescriptions.get(i)->getDoctorId() == d->getId()) {
//                        temp.add(*(prescriptions.get(i)));
//                    }
//                }
//                for (int i = 0; i < temp.size() - 1; i++) {
//                    for (int j = 0; j < temp.size() - i - 1; j++) {
//                        if (toDateInt(temp.get(j)->getDate()) < toDateInt(temp.get(j + 1)->getDate())) {
//                            Prescription swap = *(temp.get(j));
//                            *(temp.get(j)) = *(temp.get(j + 1));
//                            *(temp.get(j + 1)) = swap;
//                        }
//                    }
//                }
//                if (temp.size() == 0) cout << "No medical records found.\n";
//                for (int i = 0; i < temp.size(); i++) cout << *(temp.get(i)) << "\n";
//            }
//        }
//    } while (choice != 6);
//}
//
//void adminMenu(Admin* a) {
//    int choice;
//    do {
//        cout << "\nAdmin Panel - MediCore\n======================\n";
//        cout << "1. Add Doctor\n2. Remove Doctor\n3. View All Patients\n4. View All Doctors\n5. View All Appointments\n6. View Unpaid Bills\n7. Discharge Patient\n8. View Security Log\n9. Generate Daily Report\n10. Logout\nChoice: ";
//        cin >> choice;
//
//        if (choice == 1) { // Add Doctor
//            string name, spec, contact, pass; double fee;
//            cout << "Name: "; cin.ignore(); getline(cin, name);
//            cout << "Specialization: "; getline(cin, spec);
//            cout << "Contact (11 digits): "; cin >> contact;
//            if (!Validator::isValidContact(contact)) { cout << "Invalid contact.\n"; continue; }
//            cout << "Password: "; cin >> pass;
//            if (!Validator::isValidPassword(pass)) { cout << "Password too short.\n"; continue; }
//            cout << "Fee: "; cin >> fee;
//            if (!Validator::isPositiveFloat(fee)) { cout << "Invalid fee.\n"; continue; }
//
//            int newDId = doctors.size() > 0 ? doctors.get(doctors.size() - 1)->getId() + 1 : 1;
//            doctors.add(Doctor(newDId, name, spec, contact, pass, fee));
//            saveData();
//            cout << "Doctor added successfully. ID: " << newDId << "\n";
//
//        }
//        else if (choice == 2) { // Remove Doctor
//            for (int i = 0; i < doctors.size(); i++) cout << *(doctors.get(i)) << "\n";
//            int dId; cout << "Enter Doctor ID to remove: "; cin >> dId;
//
//            bool hasPending = false;
//            for (int i = 0; i < appointments.size(); i++) {
//                if (appointments.get(i)->getDoctorId() == dId && appointments.get(i)->getStatus() == "pending") {
//                    hasPending = true; break;
//                }
//            }
//            if (hasPending) { cout << "Cannot remove doctor with pending appointments. Cancel or reassign them first.\n"; continue; }
//
//            bool found = false;
//            for (int i = 0; i < doctors.size(); i++) {
//                if (doctors.get(i)->getId() == dId) {
//                    doctors.removeByIndex(i);
//                    saveData();
//                    cout << "Doctor removed.\n";
//                    found = true; break;
//                }
//            }
//            if (!found) cout << "Doctor not found.\n";
//
//        }
//        else if (choice == 3) { // View All Patients
//            for (int i = 0; i < patients.size(); i++) {
//                Patient* p = patients.get(i);
//                int unpaidCount = 0;
//                for (int j = 0; j < bills.size(); j++) {
//                    if (bills.get(j)->getPatientId() == p->getId() && bills.get(j)->getStatus() == "unpaid") unpaidCount++;
//                }
//                cout << *p << " | Unpaid Bills: " << unpaidCount << "\n";
//            }
//        }
//        else if (choice == 4) { // View All Doctors
//            for (int i = 0; i < doctors.size(); i++) cout << *(doctors.get(i)) << "\n";
//
//        }
//        else if (choice == 5) { // View All Appointments (Sorted Descending)
//            Storage<Appointment> temp = appointments;
//            // Manual Bubble Sort (Descending Date)
//            for (int i = 0; i < temp.size() - 1; i++) {
//                for (int j = 0; j < temp.size() - i - 1; j++) {
//                    if (toDateInt(temp.get(j)->getDate()) < toDateInt(temp.get(j + 1)->getDate())) {
//                        Appointment swap = *(temp.get(j));
//                        *(temp.get(j)) = *(temp.get(j + 1));
//                        *(temp.get(j + 1)) = swap;
//                    }
//                }
//            }
//            for (int i = 0; i < temp.size(); i++) cout << *(temp.get(i)) << "\n";
//
//        }
//        else if (choice == 6) { // View Unpaid Bills
//            cout << "--- Unpaid Bills ---\n";
//            for (int i = 0; i < bills.size(); i++) {
//                if (bills.get(i)->getStatus() == "unpaid") {
//                    cout << *(bills.get(i));
//                    if (isOverdue(bills.get(i)->getDate())) cout << " [OVERDUE]";
//                    cout << "\n";
//                }
//            }
//        }
//        else if (choice == 7) { // Discharge Patient
//            int pId; cout << "Enter Patient ID to discharge: "; cin >> pId;
//            bool cantDischarge = false;
//            for (int i = 0; i < bills.size(); i++) {
//                if (bills.get(i)->getPatientId() == pId && bills.get(i)->getStatus() == "unpaid") {
//                    cout << "Cannot discharge patient with unpaid bills.\n"; cantDischarge = true; break;
//                }
//            }
//            if (cantDischarge) continue;
//
//            for (int i = 0; i < appointments.size(); i++) {
//                if (appointments.get(i)->getPatientId() == pId && appointments.get(i)->getStatus() == "pending") {
//                    cout << "Cannot discharge patient with pending appointments.\n"; cantDischarge = true; break;
//                }
//            }
//            if (cantDischarge) continue;
//
//            FileHandler::dischargePatient(pId, patients, appointments, prescriptions, bills);
//            saveData();
//            cout << "Patient discharged and archived successfully.\n";
//
//        }
//        else if (choice == 8) { // View Security Log
//            std::ifstream file("security_log.txt");
//            if (!file || file.peek() == std::ifstream::traits_type::eof()) {
//                cout << "No security events logged.\n";
//            }
//            else {
//                string line;
//                while (getline(file, line)) cout << line << "\n";
//            }
//        }
//        else if (choice == 9) { // Daily Report
//            cout << "--- Daily Report (" << getTodayDate() << ") ---\n";
//            double rev = 0;
//            int pending = 0, completed = 0, noshow = 0, cancelled = 0;
//
//            for (int i = 0; i < bills.size(); i++) {
//                // Using .find() to avoid '\r' or space issues
//                if (bills.get(i)->getDate() == getTodayDate() && bills.get(i)->getStatus().find("paid") != string::npos)
//                    rev += bills.get(i)->getAmount();
//            }
//
//            for (int i = 0; i < appointments.size(); i++) {
//                // Only counts appointments scheduled for TODAY
//                if (appointments.get(i)->getDate() == getTodayDate()) {
//                    string stat = appointments.get(i)->getStatus();
//
//                    // .find() ignores any hidden invisible characters at the end
//                    if (stat.find("pending") != string::npos) pending++;
//                    else if (stat.find("completed") != string::npos) completed++;
//                    else if (stat.find("no-show") != string::npos) noshow++;
//                    else if (stat.find("cancelled") != string::npos) cancelled++;
//                }
//            }
//
//            cout << "Total Appointments Scheduled for Today: " << (pending + completed + noshow + cancelled)
//                << " (Pending: " << pending << " Completed: " << completed << " No-show: " << noshow << " Cancelled: " << cancelled << ")\n";
//            cout << "Revenue Collected Today: PKR " << rev << "\n";
//        }
//    } while (choice != 10);
//}
//
//int main() {
//    FileHandler::loadPatients(patients);
//    FileHandler::loadDoctors(doctors);
//    FileHandler::loadAdmins(admins);
//    FileHandler::loadAppointments(appointments);
//    FileHandler::loadBills(bills);
//    FileHandler::loadPrescriptions(prescriptions);
//
//    int role, attempts = 0;
//    bool locked = false;
//
//    do {
//        if (attempts >= 3) {
//            cout << "Account locked. Contact admin.\n";
//            locked = true; break;
//        }
//
//        cout << "\n===============================================\n";
//        cout << "  Welcome to MediCore Hospital Management System \n";
//        cout << "===============================================\n";
//        cout << "Login as:\n1. Patient\n2. Doctor\n3. Admin\n4. Exit\nChoice: ";
//        cin >> role;
//
//        if (role >= 1 && role <= 3) {
//            int id; string pass;
//            cout << "Enter ID: "; cin >> id;
//            cout << "Enter Password: "; cin >> pass;
//
//            bool success = false;
//            if (role == 1) {
//                for (int i = 0; i < patients.size(); i++) {
//                    if (patients.get(i)->getId() == id && patients.get(i)->getPassword() == pass) {
//                        FileHandler::logSecurityEvent("Patient", id, "SUCCESS");
//                        patientMenu(patients.get(i));
//                        success = true; attempts = 0; break;
//                    }
//                }
//            }
//            else if (role == 2) {
//                for (int i = 0; i < doctors.size(); i++) {
//                    if (doctors.get(i)->getId() == id && doctors.get(i)->getPassword() == pass) {
//                        FileHandler::logSecurityEvent("Doctor", id, "SUCCESS");
//                        doctorMenu(doctors.get(i));
//                        success = true; attempts = 0; break;
//                    }
//                }
//            }
//            else if (role == 3) {
//                for (int i = 0; i < admins.size(); i++) {
//                    if (admins.get(i)->getId() == id && admins.get(i)->getPassword() == pass) {
//                        FileHandler::logSecurityEvent("Admin", id, "SUCCESS");
//                        adminMenu(admins.get(i));
//                        success = true; attempts = 0; break;
//                    }
//                }
//            }
//
//            if (!success) {
//                cout << "Invalid credentials.\n";
//                string rName = role == 1 ? "Patient" : (role == 2 ? "Doctor" : "Admin");
//                FileHandler::logSecurityEvent(rName, id, "FAILED");
//                attempts++;
//            }
//        }
//    } while (role != 4 && !locked);
//
//    cout << "Exiting system. Saving data...\n";
//    saveData();
//    return 0;
//}