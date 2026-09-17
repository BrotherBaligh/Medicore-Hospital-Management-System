# 🏥 Hospital Management System (C++ / OOP)

A modular, console-based Hospital Management System engineered in C++ using core Object-Oriented Design principles. Designed to handle administrative workflows, patient tracking, appointment scheduling, billing, and system audit logging.

> **Note to recruiters & developers:** Built as a second-semester Object-Oriented Programming (OOP) project, this system demonstrates practical class hierarchy design, encapsulation, custom exception handling, and file-based data persistence without reliance on external frameworks or SQL databases.

## ✨ Key Features
* **Role-Based Administration:** Differentiates system access between administrative staff, doctors, and patients while maintaining system activity logs in `security_log.txt`.
* **Patient Lifecycle & Discharge Tracking:** Manages active patient records, treatment plans, assigned physicians, and formal discharge workflows.
* **Appointments & Prescriptions:** Handles scheduling logic linking doctors and patients, alongside automated prescription generation.
* **Automated Billing Engine:** Generates itemized bills calculated from doctor fees, prescriptions, and stay history.
* **Flat-File Database Engine:** Implements customized file serialization (`FileHandler`, `Storage`) to save and load state across multiple `.txt` record files (`patients.txt`, `doctors.txt`, `appointments.txt`, etc.).
* **Robust Input Validation:** Utilizes dedicated validation drivers (`Validator`) and custom runtime exceptions (`Exceptions.h`) to sanitize console input and prevent program crashes.

## 📸 System Architecture
> <img width="1276" height="754" alt="image" src="https://github.com/user-attachments/assets/ebcbcfd5-e8d0-4ee5-9e20-534bae4562ef" />


```text
               +-------------------+
               |   Person (Base)   |
               +---------+---------+
                         |
      +------------------+------------------+
      |                  |                  |
+-----+------+    +------+-----+    +-------+----+
|   Admin    |    |   Doctor   |    |  Patient   |
+------------+    +------------+    +------------+
