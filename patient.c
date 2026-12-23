#include "patient.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DATA_FILE "patients.txt"

static void readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
}

static int readInt(const char *prompt, int *value) {
    char line[100], extra;
    readLine(prompt, line, sizeof(line));
    if (sscanf(line, " %d %c", value, &extra) != 1) {
        printf("Invalid number.\n");
        return 0;
    }
    return 1;
}

static int validDate(const char *date) {
    int year, month, day;
    char extra;
    if (sscanf(date, "%4d-%2d-%2d%c", &year, &month, &day, &extra) != 3)
        return 0;
    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-')
        return 0;
    if (year < 1900 || month < 1 || month > 12 || day < 1 || day > 31)
        return 0;
    return 1;
}

static int equalIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        ++a;
        ++b;
    }
    return *a == '\0' && *b == '\0';
}

static Patient *findById(const Patient *head, int id) {
    while (head != NULL) {
        if (head->id == id)
            return (Patient *)head;
        head = head->next;
    }
    return NULL;
}

Patient *createPatient(int id, const char *name, int age,
                       const char *disease, const char *doctor,
                       const char *admissionDate) {
    Patient *node = (Patient *)malloc(sizeof(Patient));
    if (node == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }

    node->id = id;
    snprintf(node->name, TEXT_LENGTH, "%s", name);
    node->age = age;
    snprintf(node->disease, TEXT_LENGTH, "%s", disease);
    snprintf(node->doctor, TEXT_LENGTH, "%s", doctor);
    snprintf(node->admissionDate, sizeof(node->admissionDate), "%s", admissionDate);
    node->next = NULL;
    return node;
}

static void appendPatient(Patient **head, Patient *node) {
    if (*head == NULL) {
        *head = node;
        return;
    }
    Patient *temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = node;
}

static void printPatient(const Patient *p) {
    printf("\nPatient ID     : %d\n", p->id);
    printf("Name           : %s\n", p->name);
    printf("Age            : %d\n", p->age);
    printf("Disease        : %s\n", p->disease);
    printf("Doctor         : %s\n", p->doctor);
    printf("Admission Date : %s\n", p->admissionDate);
}

void registerPatient(Patient **head) {
    int id, age;
    char name[TEXT_LENGTH], disease[TEXT_LENGTH];
    char doctor[TEXT_LENGTH], date[11];

    if (!readInt("\nEnter patient ID: ", &id))
        return;
    if (id <= 0) {
        printf("Patient ID must be positive.\n");
        return;
    }
    if (findById(*head, id) != NULL) {
        printf("A patient with this ID already exists.\n");
        return;
    }

    readLine("Enter patient name: ", name, sizeof(name));
    readLine("Enter disease: ", disease, sizeof(disease));
    readLine("Enter doctor's name: ", doctor, sizeof(doctor));

    if (!readInt("Enter patient age: ", &age) || age < 0 || age > 130) {
        printf("Please enter a valid age (0-130).\n");
        return;
    }

    readLine("Enter admission date (YYYY-MM-DD): ", date, sizeof(date));
    if (!validDate(date)) {
        printf("Invalid date format. Use YYYY-MM-DD.\n");
        return;
    }

    if (name[0] == '\0' || disease[0] == '\0' || doctor[0] == '\0') {
        printf("Name, disease and doctor cannot be empty.\n");
        return;
    }

    Patient *node = createPatient(id, name, age, disease, doctor, date);
    if (node == NULL)
        return;

    appendPatient(head, node);
    savePatients(*head);
    printf("Patient registered successfully.\n");
}

void displayPatients(const Patient *head) {
    if (head == NULL) {
        printf("\nNo patient records found.\n");
        return;
    }

    printf("\n%-8s %-20s %-5s %-20s %-20s %-12s\n",
           "ID", "NAME", "AGE", "DISEASE", "DOCTOR", "ADMISSION");
    printf("-----------------------------------------------------------------------------------------------\n");

    while (head != NULL) {
        printf("%-8d %-20.20s %-5d %-20.20s %-20.20s %-12s\n",
               head->id, head->name, head->age, head->disease,
               head->doctor, head->admissionDate);
        head = head->next;
    }
}

void updatePatient(Patient *head) {
    int id, age;
    char name[TEXT_LENGTH], disease[TEXT_LENGTH];
    char doctor[TEXT_LENGTH], date[11];

    if (!readInt("\nEnter patient ID to update: ", &id))
        return;

    Patient *p = findById(head, id);
    if (p == NULL) {
        printf("Patient not found.\n");
        return;
    }

    printf("Enter new details for patient ID %d.\n", id);
    readLine("Enter patient name: ", name, sizeof(name));
    readLine("Enter disease: ", disease, sizeof(disease));
    readLine("Enter doctor's name: ", doctor, sizeof(doctor));

    if (!readInt("Enter patient age: ", &age) || age < 0 || age > 130) {
        printf("Please enter a valid age (0-130).\n");
        return;
    }

    readLine("Enter admission date (YYYY-MM-DD): ", date, sizeof(date));
    if (!validDate(date)) {
        printf("Invalid date format. Use YYYY-MM-DD.\n");
        return;
    }

    if (name[0] == '\0' || disease[0] == '\0' || doctor[0] == '\0') {
        printf("Name, disease and doctor cannot be empty.\n");
        return;
    }

    snprintf(p->name, sizeof(p->name), "%s", name);
    p->age = age;
    snprintf(p->disease, sizeof(p->disease), "%s", disease);
    snprintf(p->doctor, sizeof(p->doctor), "%s", doctor);
    snprintf(p->admissionDate, sizeof(p->admissionDate), "%s", date);

    savePatients(head);
    printf("Patient details updated successfully.\n");
}

void dischargePatient(Patient **head) {
    int id;
    if (!readInt("\nEnter patient ID to discharge: ", &id))
        return;

    Patient *current = *head, *previous = NULL;
    while (current != NULL && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Patient not found.\n");
        return;
    }

    if (previous == NULL)
        *head = current->next;
    else
        previous->next = current->next;

    free(current);
    savePatients(*head);
    printf("Patient discharged and record deleted successfully.\n");
}

void searchById(const Patient *head) {
    int id;
    if (!readInt("\nEnter patient ID: ", &id))
        return;

    while (head != NULL && head->id != id)
        head = head->next;

    if (head == NULL)
        printf("Patient not found.\n");
    else {
        printf("Patient found:");
        printPatient(head);
    }
}

void searchByName(const Patient *head) {
    char name[TEXT_LENGTH];
    int found = 0;
    readLine("\nEnter patient name: ", name, sizeof(name));

    while (head != NULL) {
        if (equalIgnoreCase(head->name, name)) {
            printPatient(head);
            found = 1;
        }
        head = head->next;
    }
    if (!found)
        printf("No patient found with that name.\n");
}

void searchByDisease(const Patient *head) {
    char disease[TEXT_LENGTH];
    int found = 0;
    readLine("\nEnter disease: ", disease, sizeof(disease));

    while (head != NULL) {
        if (equalIgnoreCase(head->disease, disease)) {
            printPatient(head);
            found = 1;
        }
        head = head->next;
    }
    if (!found)
        printf("No patient found with that disease.\n");
}

/* Bubble sort by ID, swapping the patient data in adjacent nodes. */
void sortById(Patient *head) {
    if (head == NULL || head->next == NULL) {
        printf("Not enough patient records to sort.\n");
        return;
    }

    int swapped;
    Patient *end = NULL;
    do {
        swapped = 0;
        Patient *p = head;
        while (p->next != end) {
            if (p->id > p->next->id) {
                Patient temp = *p;
                Patient *next = p->next;

                p->id = next->id;
                snprintf(p->name, sizeof(p->name), "%s", next->name);
                p->age = next->age;
                snprintf(p->disease, sizeof(p->disease), "%s", next->disease);
                snprintf(p->doctor, sizeof(p->doctor), "%s", next->doctor);
                snprintf(p->admissionDate, sizeof(p->admissionDate), "%s", next->admissionDate);

                next->id = temp.id;
                snprintf(next->name, sizeof(next->name), "%s", temp.name);
                next->age = temp.age;
                snprintf(next->disease, sizeof(next->disease), "%s", temp.disease);
                snprintf(next->doctor, sizeof(next->doctor), "%s", temp.doctor);
                snprintf(next->admissionDate, sizeof(next->admissionDate), "%s", temp.admissionDate);
                swapped = 1;
            }
            p = p->next;
        }
        end = p;
    } while (swapped);

    savePatients(head);
    printf("Patients sorted by ID (ascending) using Bubble Sort.\n");
}

/* Bubble sort by name, case-insensitive. */
void sortByName(Patient *head) {
    if (head == NULL || head->next == NULL) {
        printf("Not enough patient records to sort.\n");
        return;
    }

    int swapped;
    Patient *end = NULL;
    do {
        swapped = 0;
        Patient *p = head;
        while (p->next != end) {
            if (strcmp(p->name, p->next->name) > 0) {
                Patient temp = *p;
                Patient *next = p->next;

                p->id = next->id;
                snprintf(p->name, sizeof(p->name), "%s", next->name);
                p->age = next->age;
                snprintf(p->disease, sizeof(p->disease), "%s", next->disease);
                snprintf(p->doctor, sizeof(p->doctor), "%s", next->doctor);
                snprintf(p->admissionDate, sizeof(p->admissionDate), "%s", next->admissionDate);

                next->id = temp.id;
                snprintf(next->name, sizeof(next->name), "%s", temp.name);
                next->age = temp.age;
                snprintf(next->disease, sizeof(next->disease), "%s", temp.disease);
                snprintf(next->doctor, sizeof(next->doctor), "%s", temp.doctor);
                snprintf(next->admissionDate, sizeof(next->admissionDate), "%s", temp.admissionDate);
                swapped = 1;
            }
            p = p->next;
        }
        end = p;
    } while (swapped);

    savePatients(head);
    printf("Patients sorted by name (A-Z) using Bubble Sort.\n");
}

/* Bubble sort by age, ascending. */
void sortByAge(Patient *head) {
    if (head == NULL || head->next == NULL) {
        printf("Not enough patient records to sort.\n");
        return;
    }

    int swapped;
    Patient *end = NULL;
    do {
        swapped = 0;
        Patient *p = head;
        while (p->next != end) {
            if (p->age > p->next->age) {
                Patient temp = *p;
                Patient *next = p->next;

                p->id = next->id;
                snprintf(p->name, sizeof(p->name), "%s", next->name);
                p->age = next->age;
                snprintf(p->disease, sizeof(p->disease), "%s", next->disease);
                snprintf(p->doctor, sizeof(p->doctor), "%s", next->doctor);
                snprintf(p->admissionDate, sizeof(p->admissionDate), "%s", next->admissionDate);

                next->id = temp.id;
                snprintf(next->name, sizeof(next->name), "%s", temp.name);
                next->age = temp.age;
                snprintf(next->disease, sizeof(next->disease), "%s", temp.disease);
                snprintf(next->doctor, sizeof(next->doctor), "%s", temp.doctor);
                snprintf(next->admissionDate, sizeof(next->admissionDate), "%s", temp.admissionDate);
                swapped = 1;
            }
            p = p->next;
        }
        end = p;
    } while (swapped);

    savePatients(head);
    printf("Patients sorted by age (ascending) using Bubble Sort.\n");
}

void doctorWiseReport(const Patient *head) {
    char doctor[TEXT_LENGTH];
    int found = 0;
    readLine("\nEnter doctor's name for report: ", doctor, sizeof(doctor));

    printf("\nPATIENT REPORT FOR DR. %s\n", doctor);
    printf("---------------------------------------------------------------\n");
    while (head != NULL) {
        if (equalIgnoreCase(head->doctor, doctor)) {
            printPatient(head);
            found = 1;
        }
        head = head->next;
    }
    if (!found)
        printf("No patients found for this doctor.\n");
}

void admittedPatientsReport(const Patient *head) {
    printf("\n========== CURRENTLY ADMITTED PATIENTS ==========\n");
    if (head == NULL) {
        printf("There are currently no admitted patients.\n");
        return;
    }
    displayPatients(head);
    printf("\nTotal admitted patients: ");
    int count = 0;
    while (head != NULL) {
        ++count;
        head = head->next;
    }
    printf("%d\n", count);
}

void savePatients(const Patient *head) {
    FILE *file = fopen(DATA_FILE, "w");
    if (file == NULL) {
        printf("Warning: Could not save patient records.\n");
        return;
    }

    while (head != NULL) {
        fprintf(file, "%d|%s|%d|%s|%s|%s\n",
                head->id, head->name, head->age, head->disease,
                head->doctor, head->admissionDate);
        head = head->next;
    }
    fclose(file);
}

void loadPatients(Patient **head) {
    FILE *file = fopen(DATA_FILE, "r");
    if (file == NULL)
        return;

    char line[512];
    while (fgets(line, sizeof(line), file) != NULL) {
        int id, age;
        char name[TEXT_LENGTH], disease[TEXT_LENGTH];
        char doctor[TEXT_LENGTH], date[11];

        if (sscanf(line, "%d|%79[^|]|%d|%79[^|]|%79[^|]|%10[^\n]",
                   &id, name, &age, disease, doctor, date) == 6) {
            if (id > 0 && age >= 0 && age <= 130 &&
                validDate(date) && findById(*head, id) == NULL) {
                Patient *node = createPatient(id, name, age, disease, doctor, date);
                if (node != NULL)
                    appendPatient(head, node);
            }
        }
    }
    fclose(file);
}

void freePatientList(Patient **head) {
    Patient *current = *head;
    while (current != NULL) {
        Patient *next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}
