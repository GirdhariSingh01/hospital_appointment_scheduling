#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Patient {
    int id, age;
    char name[50], gender[15], disease[50], contact[15];
    struct Patient *next;
} Patient;

typedef struct Appointment {
    int id, patientID;
    char doctor[50];
    struct Appointment *next;
} Appointment;

typedef struct Emergency {
    int patientID, priority;
    struct Emergency *next;
} Emergency;

Patient *patients = NULL;
Appointment *front = NULL, *rear = NULL;
Emergency *priorityFront = NULL;

int appointmentID = 1001;
int completed = 0;

Patient *findPatient(int id) {
    Patient *temp = patients;

    while (temp) {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

int hasAppointment(int id) {
    Appointment *a = front;
    Emergency *e = priorityFront;

    while (a) {
        if (a->patientID == id)
            return 1;

        a = a->next;
    }

    while (e) {
        if (e->patientID == id)
            return 1;

        e = e->next;
    }

    return 0;
}

void registerPatient() {
    Patient *p = malloc(sizeof(Patient));

    if (!p) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter patient ID: ");
    scanf("%d", &p->id);

    if (findPatient(p->id)) {
        printf("Patient ID already exists!\n");
        free(p);
        return;
    }

    printf("Enter name: ");
    scanf(" %49[^\n]", p->name);

    printf("Enter age: ");
    scanf("%d", &p->age);

    printf("Enter gender: ");
    scanf(" %14s", p->gender);

    printf("Enter disease: ");
    scanf(" %49[^\n]", p->disease);

    printf("Enter contact: ");
    scanf(" %14s", p->contact);

    p->next = patients;
    patients = p;

    printf("Patient registered successfully!\n");
}

void displayPatients() {
    Patient *p = patients;

    if (!p) {
        printf("No patients registered.\n");
        return;
    }

    while (p) {
        printf("\nID: %d | Name: %s | Age: %d | Gender: %s | Disease: %s | Contact: %s\n",
               p->id, p->name, p->age, p->gender, p->disease, p->contact);

        p = p->next;
    }
}

void searchPatient() {
    int id;

    printf("Enter patient ID: ");
    scanf("%d", &id);

    Patient *p = findPatient(id);

    if (p)
        printf("Name: %s | Disease: %s | Age: %d\n",
               p->name, p->disease, p->age);
    else
        printf("Patient not found!\n");
}

void deletePatient() {
    int id;

    printf("Enter patient ID to delete: ");
    scanf("%d", &id);

    Patient *temp = patients;
    Patient *prev = NULL;

    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        printf("Patient not found!\n");
        return;
    }

    if (hasAppointment(id)) {
        printf("Cancel active appointments first!\n");
        return;
    }

    if (prev)
        prev->next = temp->next;
    else
        patients = temp->next;

    free(temp);

    printf("Patient deleted successfully!\n");
}

void bookAppointment() {
    int id;

    printf("Enter patient ID: ");
    scanf("%d", &id);

    if (!findPatient(id)) {
        printf("Register patient first!\n");
        return;
    }

    if (hasAppointment(id)) {
        printf("Patient already has an active appointment!\n");
        return;
    }

    Appointment *a = malloc(sizeof(Appointment));

    if (!a) {
        printf("Memory allocation failed!\n");
        return;
    }

    a->id = appointmentID++;
    a->patientID = id;

    printf("Enter doctor name: ");
    scanf(" %49[^\n]", a->doctor);

    a->next = NULL;

    if (!rear)
        front = rear = a;
    else {
        rear->next = a;
        rear = a;
    }

    printf("Appointment booked! Appointment ID: %d\n", a->id);
}

void displayAppointments() {
    Appointment *a = front;

    if (!a) {
        printf("No normal appointments.\n");
        return;
    }

    while (a) {
        Patient *p = findPatient(a->patientID);

        printf("Appointment: %d | Patient: %s | Doctor: %s\n",
               a->id, p->name, a->doctor);

        a = a->next;
    }
}

void callNextPatient() {
    if (!front) {
        printf("No appointments waiting!\n");
        return;
    }

    Appointment *temp = front;
    Patient *p = findPatient(temp->patientID);

    printf("Now treating: %s | Doctor: %s\n",
           p->name, temp->doctor);

    front = front->next;

    if (!front)
        rear = NULL;

    free(temp);
    completed++;
}

void cancelAppointment() {
    int id;

    printf("Enter appointment ID: ");
    scanf("%d", &id);

    Appointment *temp = front;
    Appointment *prev = NULL;

    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        printf("Appointment not found!\n");
        return;
    }

    if (prev)
        prev->next = temp->next;
    else
        front = temp->next;

    if (rear == temp)
        rear = prev;

    free(temp);

    printf("Appointment cancelled!\n");
}

void registerEmergency() {
    int id, priority;

    printf("Enter patient ID: ");
    scanf("%d", &id);

    if (!findPatient(id)) {
        printf("Register patient first!\n");
        return;
    }

    if (hasAppointment(id)) {
        printf("Patient already has an active appointment!\n");
        return;
    }

    printf("Priority (1=High, 2=Medium, 3=Low): ");
    scanf("%d", &priority);

    if (priority < 1 || priority > 3) {
        printf("Invalid priority!\n");
        return;
    }

    Emergency *e = malloc(sizeof(Emergency));

    if (!e) {
        printf("Memory allocation failed!\n");
        return;
    }

    e->patientID = id;
    e->priority = priority;

    Emergency **ptr = &priorityFront;

    while (*ptr && (*ptr)->priority <= priority)
        ptr = &(*ptr)->next;

    e->next = *ptr;
    *ptr = e;

    printf("Emergency patient registered!\n");
}

void displayEmergency() {
    Emergency *e = priorityFront;

    if (!e) {
        printf("No emergency patients!\n");
        return;
    }

    while (e) {
        Patient *p = findPatient(e->patientID);

        printf("Patient: %s | Disease: %s | Priority: %d\n",
               p->name, p->disease, e->priority);

        e = e->next;
    }
}

void treatEmergency() {
    if (!priorityFront) {
        printf("No emergency patients waiting!\n");
        return;
    }

    Emergency *temp = priorityFront;
    Patient *p = findPatient(temp->patientID);

    printf("Emergency treatment: %s | Disease: %s\n",
           p->name, p->disease);

    priorityFront = priorityFront->next;

    free(temp);
    completed++;
}

void hospitalStatistics() {
    int total = 0, normal = 0, emergency = 0;

    Patient *p = patients;
    Appointment *a = front;
    Emergency *e = priorityFront;

    while (p) {
        total++;
        p = p->next;
    }

    while (a) {
        normal++;
        a = a->next;
    }

    while (e) {
        emergency++;
        e = e->next;
    }

    printf("\n----- HOSPITAL STATISTICS -----\n");
    printf("Registered Patients: %d\n", total);
    printf("Normal Appointments Waiting: %d\n", normal);
    printf("Emergency Patients Waiting: %d\n", emergency);
    printf("Completed Treatments: %d\n", completed);
}

void freeAllMemory() {
    while (patients) {
        Patient *temp = patients;
        patients = patients->next;
        free(temp);
    }

    while (front) {
        Appointment *temp = front;
        front = front->next;
        free(temp);
    }

    while (priorityFront) {
        Emergency *temp = priorityFront;
        priorityFront = priorityFront->next;
        free(temp);
    }

    rear = NULL;
}

int main() {
    int choice;

    do {
        printf("\n===== HOSPITAL APPOINTMENT SYSTEM =====\n");
        printf("1. Register Patient\n");
        printf("2. Display Patients\n");
        printf("3. Search Patient\n");
        printf("4. Delete Patient\n");
        printf("5. Book Appointment\n");
        printf("6. Display Appointments\n");
        printf("7. Call Next Patient\n");
        printf("8. Cancel Appointment\n");
        printf("9. Register Emergency Patient\n");
        printf("10. Display Emergency Queue\n");
        printf("11. Treat Emergency Patient\n");
        printf("12. Hospital Statistics\n");
        printf("13. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: registerPatient(); break;
            case 2: displayPatients(); break;
            case 3: searchPatient(); break;
            case 4: deletePatient(); break;
            case 5: bookAppointment(); break;
            case 6: displayAppointments(); break;
            case 7: callNextPatient(); break;
            case 8: cancelAppointment(); break;
            case 9: registerEmergency(); break;
            case 10: displayEmergency(); break;
            case 11: treatEmergency(); break;
            case 12: hospitalStatistics(); break;
            case 13: printf("Thank you for using the system!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 13);

    freeAllMemory();

    return 0;
}
