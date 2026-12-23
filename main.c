#include "patient.h"

#include <stdio.h>

int main(void) {
    Patient *head = NULL;
    int choice;

    loadPatients(&head);

    do {
        printf("\n============================================\n");
        printf("       HOSPITAL PATIENT MANAGEMENT SYSTEM\n");
        printf("============================================\n");
        printf("1. Patient Registration\n");
        printf("2. Update Patient Details\n");
        printf("3. Discharge Patient\n");
        printf("4. Display All Patients\n");
        printf("5. Search Patient by ID\n");
        printf("6. Search Patient by Name\n");
        printf("7. Search Patient by Disease\n");
        printf("8. Sort Patients by ID\n");
        printf("9. Sort Patients by Name\n");
        printf("10. Sort Patients by Age\n");
        printf("11. Doctor-wise Report\n");
        printf("12. Currently Admitted Patients Report\n");
        printf("13. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            printf("Invalid input. Enter a menu number.\n");
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* discard invalid input */
            }
            continue;
        }
        /* Consume the newline so fgets in patient.c reads the next prompt. */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* discard extra characters */
        }

        switch (choice) {
            case 1: registerPatient(&head); break;
            case 2: updatePatient(head); break;
            case 3: dischargePatient(&head); break;
            case 4: displayPatients(head); break;
            case 5: searchById(head); break;
            case 6: searchByName(head); break;
            case 7: searchByDisease(head); break;
            case 8: sortById(head); break;
            case 9: sortByName(head); break;
            case 10: sortByAge(head); break;
            case 11: doctorWiseReport(head); break;
            case 12: admittedPatientsReport(head); break;
            case 13:
                savePatients(head);
                freePatientList(&head);
                printf("Patient records saved. Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please select 1-13.\n");
        }
    } while (choice != 13);

    return 0;
}
