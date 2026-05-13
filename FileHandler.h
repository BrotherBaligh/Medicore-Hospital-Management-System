#pragma once
#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Admin.h"
#include <string>
#include <fstream>
#include <sstream>

class FileHandler {
public:
    static void loadPatients(Storage<Patient>& patients);
    static void savePatients(const Storage<Patient>& patients);

    static void loadDoctors(Storage<Doctor>& doctors);
    static void saveDoctors(const Storage<Doctor>& doctors);

    static void loadAppointments(Storage<Appointment>& appointments);
    static void saveAppointments(const Storage<Appointment>& appointments);

    static void loadBills(Storage<Bill>& bills);
    static void saveBills(const Storage<Bill>& bills);

    static void loadPrescriptions(Storage<Prescription>& prescriptions);
    static void savePrescriptions(const Storage<Prescription>& prescriptions);

    static void loadAdmins(Storage<Admin>& admins);
    static void logSecurityEvent(const std::string& role, int id, const std::string& result);
    static void dischargePatient(int patientId, Storage<Patient>& patients, Storage<Appointment>& appts, Storage<Prescription>& pres, Storage<Bill>& bills);
};