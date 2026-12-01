
#ifndef PATIENT_H
#define PATIENT_H
#include <pthread.h>

extern pthread_mutex_t lock;
typedef struct Patient
{
    int id;
    char name[100];
    int age;
    char soundLevels[50];
    char brainActivity[50];

    char symptoms[200];
    int cbtSessions;
    int mindfulnessSessions;
    int soundTherapySessions;

    char medications[200];

    struct Patient *next;

} Patient,PatientRecord;

void addPatient(Patient **head);
void authenticateUser(void);
void displayPatients(Patient *head);
void searchPatient(Patient *head);
void manageSessions(Patient *head);
void displayTinnitusTracks(void);
void savePatients(Patient *head);
void loadPatients(Patient **head);
void logAction(const char *action);
void generateReport(Patient *head);
void addReminder(Patient *head);
void displayReminders(void);
void filterPatients(Patient *head);
void displayLogs(void);
void writeToFIFO(const char *message);
void createFIFO(void);
void *readFromFIFO(void *arg);
void *sessionThreadFunc(void *arg);
void startSessionManagement(Patient *patient);
#endif
