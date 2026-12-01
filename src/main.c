
#include <stdio.h>
#include <stdlib.h>
#include "patient.h"
#include <signal.h>
#include <pthread.h>
void displayMenu()
{
    printf("\n============================================\n");
    printf("   TINNITUS MANAGEMENT AND ANALYSIS SYSTEM\n");
    printf("============================================\n");

    printf("1.  Authentication\n");
    printf("2.  Add Patient\n");
    printf("3.  Search Patient\n");
    printf("4.  Display All Patients\n");
    printf("5.  Manage Therapy Sessions\n");
    printf("6.  Display Tinnitus Tracks\n");
    printf("7.  Save Patient Data\n");
    printf("8.  Load Patient Data\n");
    printf("9.  Activity Logging\n");
    printf("10. Generate Patient Report\n");
    printf("11. Add Appointment Reminder\n");
    printf("12. Display Reminders\n");
    printf("13. Filter Patients\n");
    printf("14. Exit\n");

    printf("============================================\n");
    printf("Enter your choice: ");
}
void handleSignal(int signal)
{
    if (signal == SIGINT)
    {
        printf("\n\nCtrl+C detected! Exiting Tinnitus Management System.\n");
        exit(0);
    }
}
int main()
{
    int choice;
    Patient *head = NULL;
    createFIFO();
   pthread_t fifoThread;

int result = pthread_create(&fifoThread, NULL, readFromFIFO, NULL);

if (result != 0)
{
    printf("\nError creating FIFO reader thread!\n");
    return 1;
}

pthread_detach(fifoThread);
    signal(SIGINT, handleSignal);
    while (1)
    {
        displayMenu();

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice)
        {
            case 1:
                authenticateUser();
                break;

            case 2:
                addPatient(&head);
                break;

            case 3:
                searchPatient(head);
                break;

            case 4:
                displayPatients(head);
                break;

            case 5:
                manageSessions(head);
                break;

            case 6:
                displayTinnitusTracks();
                break;

            case 7:
                savePatients(head);
                break;

            case 8:
                loadPatients(&head);
                break;

            case 9:
                displayLogs();
                break;

            case 10:
                generateReport(head);
                break;

            case 11:
                 addReminder(head);
                break;

            case 12:
                displayReminders();
                break;

            case 13:
                filterPatients(head);
                break;

            case 14:
                printf("\nExiting Tinnitus Management System. Goodbye!\n");
                return 0;

            default:
                printf("\nInvalid choice! Please select between 1 and 14.\n");
        }
    }

    return 0;
}
