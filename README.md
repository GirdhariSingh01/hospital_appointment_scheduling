# Hospital Appointment Scheduling System

A menu-driven backend application developed in **C Language** to manage patient records, normal appointments, and emergency appointments using fundamental Data Structures and Algorithms.

##  Project Overview

The Hospital Appointment Scheduling System is a menu-driven C application designed to manage basic hospital operations efficiently.

This project demonstrates the practical implementation of:

- Singly Linked List
- Queue (FIFO)
- Priority Queue


##  Project Objectives

- Maintain patient records.
- Schedule normal appointments.
- Manage emergency patients according to priority.
- Search and delete patient records.
- Track hospital activities and statistics.
- Understand practical applications of data structures.

##  Data Structures Implemented

### 1. Singly Linked List – Patient Management

Used to store and manage patient information dynamically.

**Operations:**
- Register Patient
- Display Patients
- Search Patient
- Delete Patient

### 2. Queue – Normal Appointment Management

Used to manage regular appointments following the FIFO (First In, First Out) principle.

**Operations:**
- Book Appointment
- Display Appointments
- Call Next Patient
- Cancel Appointment

### 3. Priority Queue – Emergency Management

Used to manage emergency patients according to their priority levels.

**Priority Levels:**

| Priority | Level |
|---|---|
| 1 | High Priority |
| 2 | Medium Priority |
| 3 | Low Priority |

**Operations:**
- Register Emergency Patient
- Display Emergency Queue
- Treat Emergency Patient

##  Features

1. Patient Registration
   
   - Register new patients with unique patient IDs.
   - Store name, age, gender, disease, and contact details.
   - Prevent duplicate patient IDs.

2. Display Patients
   
   - View all registered patient records.

3. Search Patient
   
   - Search patient records using patient ID.

4. Delete Patient
   
   - Delete patient records.
   - Prevent deletion if an active appointment exists.

5. Book Appointment
   
   - Book appointments for registered patients.
   - Automatically generate unique appointment IDs.
   - Prevent multiple active appointments for the same patient.

6. Display Appointments
   
   - View all pending normal appointments.
   - Display appointment ID, patient name, and doctor name.

7. Call Next Patient
   
   - Process normal appointments using FIFO (First In, First Out).
   - Automatically update completed treatment count.

8. Cancel Appointment
   
   - Cancel appointments using appointment ID.
   - Maintain queue links after cancellation.

9. Emergency Patient Registration
   
   - Register emergency patients.
   - Assign priority levels (High, Medium, Low).
   - Automatically arrange patients according to priority.

10. Display Emergency Queue
    
    - View emergency patients with disease and priority details.

11. Treat Emergency Patient
    
    - Treat the highest-priority emergency patient first.
    - Remove the treated patient from the emergency queue.

12. Hospital Statistics
    
    - Display total registered patients.
    - Show normal appointments waiting.
    - Show emergency patients waiting.
    - Display completed treatments.

## Limitations

Data may not persist after program termination if file handling is not implemented.

## Future Improvements

- Add doctor registration and management.
- Implement date and time-based appointment booking.
- Store patient records permanently using file handling.
- Add a login system for better security.
- Develop a simple graphical user interface.

## Conclusion

This project demonstrates the practical implementation of Data Structures and C programming concepts to manage patient records, appointments, and emergency cases efficiently.
