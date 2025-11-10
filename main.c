#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STD_TYPES.h"1


#define MAX_NAME_LEN 50
#define MAX_GENDER_LEN 10
#define ADMIN_PASSWORD 1234
#define MAX_PASSWORD_ATTEMPTS 3
#define TOTAL_SLOTS 5


typedef struct Patient {
    u32 id;
    char name[MAX_NAME_LEN];
    u16 age;
    char gender[MAX_GENDER_LEN];
    s8 reservedSlot; // -1 means no reservation
    struct Patient *next;
} Patient;

const char *timeSlots[TOTAL_SLOTS] = {
    "2:00pm - 2:30pm",
    "2:30pm - 3:00pm",
    "3:00pm - 3:30pm",
    "4:00pm - 4:30pm",
    "4:30pm - 5:00pm"
};
s8 slotStatus[TOTAL_SLOTS] = {0};

Patient *patientList = NULL;

// Function declarations
void adminMenu();
void userMenu();
Patient *findPatient(u32 id);
void addNewPatient();
void updatePatient();
void makeReservation();
void removeReservation();
void displayPatient();
void showAllReservations();

int main() {
    u16 mode;

    while (1) {
        printf("\nClinic Management System\n");
        printf("Select mode:\n1. Admin\n2. User\n3. Exit Program\nChoice: ");
        scanf("%hu", &mode);

        if (mode == 1) {
            adminMenu();
        } else if (mode == 2) {
            userMenu();
        } else if (mode == 3) {
            printf("Exiting program. Goodbye!\n");
            break;
        } else {
            printf("Invalid option. Please try again.\n");
        }
    }

    // Free allocated memory
    Patient *temp;
    while (patientList != NULL) {
        temp = patientList;
        patientList = patientList->next;
        free(temp);
    }

    return 0;
}

void adminMenu() {
    u16 password;
    u8 attempts = 0;

    while (attempts < MAX_PASSWORD_ATTEMPTS) {
        printf("Enter admin password: ");
        scanf("%hu", &password);
        if (password == ADMIN_PASSWORD) {
            printf("Access granted.\n");
            break;
        } else {
            printf("Incorrect password.\n");
            attempts++;
        }
    }

    if (attempts == MAX_PASSWORD_ATTEMPTS) {
        printf("Too many failed attempts. Returning to main menu.\n");
        return;
    }

    u16 choice;
    do {
        printf("\nAdmin Options:\n");
        printf("1. Add New Patient\n");
        printf("2. Edit Patient Record\n");
        printf("3. Reserve Time Slot\n");
        printf("4. Cancel Reservation\n");
        printf("5. Return to Main Menu\n");
        printf("Select option: ");
        scanf("%hu", &choice);

        switch (choice) {
            case 1: addNewPatient(); break;
            case 2: updatePatient(); break;
            case 3: makeReservation(); break;
            case 4: removeReservation(); break;
            case 5: printf("Returning to main menu.\n"); break;
            default: printf("Invalid option.\n");
        }

    } while (choice != 5);
}

void userMenu() {
    u16 choice;
    do {
        printf("\nUser Options:\n");
        printf("1. View Patient Record\n");
        printf("2. View All Reservations\n");
        printf("3. Return to Main Menu\n");
        printf("Select option: ");
        scanf("%hu", &choice);

        switch (choice) {
            case 1: displayPatient(); break;
            case 2: showAllReservations(); break;
            case 3: printf("Returning to main menu.\n"); break;
            default: printf("Invalid option.\n");
        }

    } while (choice != 3);
}

Patient *findPatient(u32 id) {
    Patient *current = patientList;
    while (current != NULL) {
        if (current->id == id) return current;
        current = current->next;
    }
    return NULL;
}

void addNewPatient() {
    u32 id;
    printf("Enter patient ID: ");
    scanf("%lu", &id);

    if (findPatient(id)) {
        printf("Patient ID already exists.\n");
        return;
    }

    Patient *newPatient = (Patient *)malloc(sizeof(Patient));
    if (!newPatient) {
        printf("Memory allocation failed.\n");
        return;
    }

    newPatient->id = id;
    printf("Enter patient name: ");
    scanf("%s", newPatient->name);
    printf("Enter age: ");
    scanf("%hu", &newPatient->age);
    printf("Enter gender: ");
    scanf("%s", newPatient->gender);
    newPatient->reservedSlot = -1;
    newPatient->next = patientList;
    patientList = newPatient;

    printf("Patient added successfully.\n");
}

void updatePatient() {
    u32 id;
    printf("Enter patient ID to update: ");
    scanf("%lu", &id);

    Patient *patient = findPatient(id);
    if (!patient) {
        printf("Patient not found.\n");
        return;
    }

    printf("Enter new name: ");
    scanf("%s", patient->name);
    printf("Enter new age: ");
    scanf("%hu", &patient->age);
    printf("Enter new gender: ");
    scanf("%s", patient->gender);

    printf("Patient record updated.\n");
}

void makeReservation() {
    printf("Available Time Slots:\n");
    for (u16 i = 0; i < TOTAL_SLOTS; i++) {
        if (!slotStatus[i]) {
            printf("%hu. %s\n", i + 1, timeSlots[i]);
        }
    }

    u32 id;
    printf("Enter patient ID: ");
    scanf("%lu", &id);

    Patient *patient = findPatient(id);
    if (!patient) {
        printf("Patient not found.\n");
        return;
    }

    u16 slotChoice;
    printf("Select time slot: ");
    scanf("%hu", &slotChoice);

    if (slotChoice < 1 || slotChoice > TOTAL_SLOTS || slotStatus[slotChoice - 1]) {
        printf("Invalid or unavailable slot.\n");
        return;
    }

    slotStatus[slotChoice - 1] = 1;
    patient->reservedSlot = slotChoice - 1;
    printf("Reservation successful.\n");
}

void removeReservation() {
    u32 id;
    printf("Enter patient ID to cancel reservation: ");
    scanf("%lu", &id);

    Patient *patient = findPatient(id);
    if (!patient || patient->reservedSlot == -1) {
        printf("No reservation found for this patient.\n");
        return;
    }

    slotStatus[patient->reservedSlot] = 0;
    patient->reservedSlot = -1;
    printf("Reservation cancelled.\n");
}

void displayPatient() {
    u32 id;
    printf("Enter patient ID: ");
    scanf("%lu", &id);

    Patient *patient = findPatient(id);
    if (!patient) {
        printf("Patient not found.\n");
        return;
    }

    printf("\nPatient Details:\n");
    printf("ID: %lu\n", patient->id);
    printf("Name: %s\n", patient->name);
    printf("Age: %hu\n", patient->age);
    printf("Gender: %s\n", patient->gender);
    if (patient->reservedSlot != -1) {
        printf("Reserved Slot: %s\n", timeSlots[patient->reservedSlot]);
    } else {
        printf("Reserved Slot: None\n");
    }
}

void showAllReservations() {
    printf("\nToday's Reservations:\n");
    for (u16 i = 0; i < TOTAL_SLOTS; i++) {
        if (slotStatus[i]) {
            Patient *current = patientList;
            while (current != NULL) {
                if (current->reservedSlot == i) {
                    printf("%s: Patient ID %lu\n", timeSlots[i], current->id);
                }
                current = current->next;
            }
        }
    }
}
