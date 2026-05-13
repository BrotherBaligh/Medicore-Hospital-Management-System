#define _CRT_SECURE_NO_WARNINGS
#include "FileHandler.h"
#include <iostream>
#include <ctime>

void FileHandler::loadAdmins(Storage<Admin>& admins) {
    std::ifstream file("admin.txt");
    if (!file) return;
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idStr, name, password;
        std::getline(ss, idStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, password, ',');
        if (!idStr.empty()) admins.add(Admin(std::stoi(idStr), name, password));
    }
}

void FileHandler::logSecurityEvent(const std::string& role, int id, const std::string& result) {
    std::ofstream file("security_log.txt", std::ios::app);
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char timeStr[20];
    strftime(timeStr, sizeof(timeStr), "%d-%m-%Y %H:%M:%S", ltm);
    file << timeStr << "," << role << "," << id << "," << result << "\n";
}

void FileHandler::dischargePatient(int patientId, Storage<Patient>& patients, Storage<Appointment>& appts, Storage<Prescription>& pres, Storage<Bill>& bills) {
    std::ofstream dischargedFile("discharged.txt", std::ios::app);

    for (int i = 0; i < patients.size(); i++) {
        if (patients.get(i)->getId() == patientId) {
            Patient* p = patients.get(i);
            dischargedFile << "PATIENT," << p->getId() << "," << p->getName() << "," << p->getBalance() << "\n";
            patients.removeByIndex(i);
            break;
        }
    }

    for (int i = appts.size() - 1; i >= 0; i--) {
        if (appts.get(i)->getPatientId() == patientId) {
            dischargedFile << "APPT," << appts.get(i)->getId() << "\n";
            appts.removeByIndex(i);
        }
    }
    for (int i = bills.size() - 1; i >= 0; i--) {
        if (bills.get(i)->getPatientId() == patientId) {
            dischargedFile << "BILL," << bills.get(i)->getId() << "\n";
            bills.removeByIndex(i);
        }
    }
}

void FileHandler::loadAppointments(Storage<Appointment>& appointments) {
    std::ifstream file("appointments.txt");
    if (!file) return;

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string aIdStr, pIdStr, dIdStr, date, slot, status;

        std::getline(ss, aIdStr, ',');
        std::getline(ss, pIdStr, ',');
        std::getline(ss, dIdStr, ',');
        std::getline(ss, date, ',');
        std::getline(ss, slot, ',');
        std::getline(ss, status, ',');

        if (aIdStr.empty()) continue;

        Appointment a(std::stoi(aIdStr), std::stoi(pIdStr), std::stoi(dIdStr), date, slot, status);
        appointments.add(a);
    }
}

void FileHandler::saveAppointments(const Storage<Appointment>& appointments) {
    std::ofstream file("appointments.txt");
    file << "appointment_id,patient_id,doctor_id,date,time_slot,status\n";
    for (int i = 0; i < appointments.size(); i++) {
        Appointment* a = appointments.get(i);
        file << a->getId() << "," << a->getPatientId() << "," << a->getDoctorId() << ","
            << a->getDate() << "," << a->getTimeSlot() << "," << a->getStatus() << "\n";
    }
}

void FileHandler::loadBills(Storage<Bill>& bills) {
    std::ifstream file("bills.txt");
    if (!file) return;

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string bIdStr, pIdStr, aIdStr, amtStr, status, date;

        std::getline(ss, bIdStr, ',');
        std::getline(ss, pIdStr, ',');
        std::getline(ss, aIdStr, ',');
        std::getline(ss, amtStr, ',');
        std::getline(ss, status, ',');
        std::getline(ss, date, ',');

        if (bIdStr.empty()) continue;

        Bill b(std::stoi(bIdStr), std::stoi(pIdStr), std::stoi(aIdStr), std::stod(amtStr), status, date);
        bills.add(b);
    }
}

void FileHandler::saveBills(const Storage<Bill>& bills) {
    std::ofstream file("bills.txt");
    file << "bill_id,patient_id,appointment_id,amount,status,date\n";
    for (int i = 0; i < bills.size(); i++) {
        Bill* b = bills.get(i);
        file << b->getId() << "," << b->getPatientId() << "," << b->getAppointmentId() << ","
            << b->getAmount() << "," << b->getStatus() << "," << b->getDate() << "\n";
    }
}

void FileHandler::loadPrescriptions(Storage<Prescription>& prescriptions) {
    std::ifstream file("prescriptions.txt");
    if (!file) return;

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string rxIdStr, aIdStr, pIdStr, dIdStr, date, meds, notes;

        std::getline(ss, rxIdStr, ',');
        std::getline(ss, aIdStr, ',');
        std::getline(ss, pIdStr, ',');
        std::getline(ss, dIdStr, ',');
        std::getline(ss, date, ',');
        std::getline(ss, meds, ',');
        std::getline(ss, notes, ',');

        if (rxIdStr.empty()) continue;

        Prescription rx(std::stoi(rxIdStr), std::stoi(aIdStr), std::stoi(pIdStr), std::stoi(dIdStr), date, meds, notes);
        prescriptions.add(rx);
    }
}

void FileHandler::savePrescriptions(const Storage<Prescription>& prescriptions) {
    std::ofstream file("prescriptions.txt");
    file << "prescription_id,appointment_id,patient_id,doctor_id,date,medicines,notes\n";
    for (int i = 0; i < prescriptions.size(); i++) {
        Prescription* p = prescriptions.get(i);
        file << p->getId() << "," << p->getAppointmentId() << "," << p->getPatientId() << ","
            << p->getDoctorId() << "," << p->getDate() << "," << p->getMedicines() << "," << p->getNotes() << "\n";
    }
}

void FileHandler::loadPatients(Storage<Patient>& patients) {
    std::ifstream file("patients.txt");
    if (!file) return;

    std::string line, temp;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idStr, name, ageStr, genderStr, contact, password, balStr;

        std::getline(ss, idStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, ageStr, ',');
        std::getline(ss, genderStr, ',');
        std::getline(ss, contact, ',');
        std::getline(ss, password, ',');
        std::getline(ss, balStr, ',');

        if (idStr.empty()) continue;

        Patient p(std::stoi(idStr), name, std::stoi(ageStr), genderStr[0], contact, password, std::stod(balStr));
        patients.add(p);
    }
}

void FileHandler::savePatients(const Storage<Patient>& patients) {
    std::ofstream file("patients.txt");
    file << "patient_id,name,age,gender,contact,password,balance\n";
    for (int i = 0; i < patients.size(); i++) {
        Patient* p = patients.get(i);
        file << p->getId() << "," << p->getName() << ",0,U,,"
            << p->getPassword() << "," << p->getBalance() << "\n";
    }
}

void FileHandler::loadDoctors(Storage<Doctor>& doctors) {
    std::ifstream file("doctors.txt");
    if (!file) return;

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idStr, name, spec, contact, password, feeStr;

        std::getline(ss, idStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, spec, ',');
        std::getline(ss, contact, ',');
        std::getline(ss, password, ',');
        std::getline(ss, feeStr, ',');

        if (idStr.empty()) continue;

        Doctor d(std::stoi(idStr), name, spec, contact, password, std::stod(feeStr));
        doctors.add(d);
    }
}

void FileHandler::saveDoctors(const Storage<Doctor>& doctors) {
    std::ofstream file("doctors.txt");

    file << "doctor_id,name,specialization,contact,password,fee\n";

    for (int i = 0; i < doctors.size(); i++) {
        Doctor* d = doctors.get(i);
        file << d->getId() << "," << d->getName() << "," << d->getSpecialization() << ","
            << "00000000000" << ","
            << d->getPassword() << "," << d->getFee() << "\n";
    }
}