#ifndef PATIENT_H
#define PATIENT_H

#define TEXT_LENGTH 80

typedef struct Patient {
    int id;
    char name[TEXT_LENGTH];
    int age;
    char disease[TEXT_LENGTH];
    char doctor[TEXT_LENGTH];
    char admissionDate[11]; /* YYYY-MM-DD */
    struct Patient *next;
} Patient;

Patient *createPatient(int id, const char *name, int age,
                       const char *disease, const char *doctor,
                       const char *admissionDate);

void registerPatient(Patient **head);
void displayPatients(const Patient *head);
void updatePatient(Patient *head);
void dischargePatient(Patient **head);

void searchById(const Patient *head);
void searchByName(const Patient *head);
void searchByDisease(const Patient *head);

void sortById(Patient *head);
void sortByName(Patient *head);
void sortByAge(Patient *head);

void doctorWiseReport(const Patient *head);
void admittedPatientsReport(const Patient *head);

void savePatients(const Patient *head);
void loadPatients(Patient **head);
void freePatientList(Patient **head);

#endif
