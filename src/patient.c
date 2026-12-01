
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "patient.h"
#include <time.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
#define FIFO_PATH "/tmp/tinnitus_fifo"
void addPatient(Patient **head)
{
    Patient *newPatient;

    // Allocate memory for a new patient
    newPatient = malloc(sizeof(Patient));

    // Check memory allocation
    if (newPatient == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    // Take patient information
    printf("\nEnter Patient ID: ");
    scanf("%d", &newPatient->id);

    printf("Enter Patient Name: ");
    scanf(" %99[^\n]", newPatient->name);

    printf("Enter Patient Age: ");
    scanf("%d", &newPatient->age);

    // Initialize remaining fields
    printf("Enter Sound Levels (low/normal/high): ");
    scanf(" %49s", newPatient->soundLevels);

    printf("Enter Brain Activity (normal/abnormal): ");
    scanf(" %49s", newPatient->brainActivity);

    printf("Enter Symptoms: ");
    scanf(" %199[^\n]", newPatient->symptoms);
    strcpy(newPatient->medications, "Not recorded");

    newPatient->cbtSessions = 0;
    newPatient->mindfulnessSessions = 0;
    newPatient->soundTherapySessions = 0;

    // New node initially points to NULL
    newPatient->next = NULL;

    // Insert at the beginning of linked list
    newPatient->next = *head;
    *head = newPatient;

    printf("\nPatient added successfully!\n");
    logAction("New patient added");
}

//          DISPLAYING ALL PATIENT FUNCTION
void displayPatients(Patient *head)
{
    Patient *current = head;

    if (current == NULL)
    {
        printf("\nNo patients found!\n");
        return;
    }

    printf("\n========== PATIENT RECORDS ==========\n");

    while (current != NULL)
    {
        printf("\nPatient ID: %d", current->id);
        printf("\nPatient Name: %s", current->name);
        printf("\nPatient Age: %d", current->age);
        printf("\nSound Levels: %s", current->soundLevels);
        printf("\nBrain Activity: %s", current->brainActivity);
        printf("\nSymptoms: %s\n", current->symptoms);

        current = current->next;
    }
}
void searchPatient(Patient *head)
{
    int searchID;
    Patient *current = head;

    if (current == NULL)
    {
        printf("\nNo patients available!\n");
        return;
    }

    printf("\nEnter Patient ID to search: ");
    scanf("%d", &searchID);

    while (current != NULL)
    {
        if (current->id == searchID)
        {
            printf("\nPatient Found!\n");
            printf("Patient ID: %d\n", current->id);
            printf("Patient Name: %s\n", current->name);
            printf("Patient Age: %d\n", current->age);
            printf("Sound Levels: %s\n", current->soundLevels);
            printf("Brain Activity: %s\n", current->brainActivity);
            printf("Symptoms: %s\n", current->symptoms);

            return;
        }

        current = current->next;
    }

    printf("\nPatient with ID %d not found!\n", searchID);
}
void manageSessions(Patient *head)
{
    int searchID;
    int choice;

    Patient *current = head;

    if (current == NULL)
    {
        printf("\nNo patients available!\n");
        return;
    }

    printf("\nEnter Patient ID: ");
    scanf("%d", &searchID);

    // Search for the patient
    while (current != NULL && current->id != searchID)
    {
        current = current->next;
    }

    if (current == NULL)
    {
        printf("\nPatient not found!\n");
        return;
    }

    printf("\nPatient Found: %s\n", current->name);

    printf("\n========== THERAPY SESSIONS ==========\n");
    printf("1. CBT Sessions\n");
    printf("2. Mindfulness Sessions\n");
    printf("3. Sound Therapy Sessions\n");

    printf("\nSelect session type: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            pthread_mutex_lock(&lock);

            current->cbtSessions++;

            pthread_mutex_unlock(&lock);

            printf("\nCBT session updated successfully!\n");
            logAction("Therapy session updated");
            startSessionManagement(current);
            break;

        case 2:
       pthread_mutex_lock(&lock);
            current->mindfulnessSessions++;

            

            pthread_mutex_unlock(&lock);
            printf("\nMindfulness session updated successfully!\n");
            logAction("Therapy session updated");
            startSessionManagement(current);

            break;

        case 3:
        pthread_mutex_lock(&lock);

            current->soundTherapySessions++;

            pthread_mutex_unlock(&lock);
            printf("\nSound therapy session updated successfully!\n");
            logAction("Therapy session updated");
            startSessionManagement(current);

            break;


        default:
            printf("\nInvalid session choice!\n");
    }
  

    printf("\nCurrent Session Counts:\n");
    printf("CBT: %d\n", current->cbtSessions);
    printf("Mindfulness: %d\n", current->mindfulnessSessions);
    printf("Sound Therapy: %d\n", current->soundTherapySessions);
    
}
void displayTinnitusTracks(void)
{
    printf("\n========== TINNITUS THERAPY TRACKS ==========\n");

    printf("1. Gentle Rain\n");
    printf("2. Ocean Waves\n");
    printf("3. Forest Ambience\n");
    printf("4. White Noise\n");
    printf("5. Soft Piano\n");
}
void savePatients(Patient *head)
{
    FILE *file = fopen("data/Patients.dat", "wb");

    if (file == NULL)
    {
        printf("\nError opening patient file!\n");
        return;
    }

    Patient *current = head;

    while (current != NULL)
    {
        PatientRecord record;

        record.id = current->id;
        strcpy(record.name, current->name);
        record.age = current->age;

        strcpy(record.soundLevels, current->soundLevels);
        
        strcpy(record.brainActivity, current->brainActivity);

        strcpy(record.symptoms, current->symptoms);
        record.cbtSessions = current->cbtSessions;
        record.mindfulnessSessions = current->mindfulnessSessions;
        record.soundTherapySessions = current->soundTherapySessions;

        strcpy(record.medications, current->medications);

        if (fwrite(&record, sizeof(PatientRecord), 1, file) != 1)
        {
            printf("\nError saving patient record!\n");
            fclose(file);
            return;
}
        current = current->next;
    }


    if (fclose(file) != 0)
{
    printf("\nError closing patient file!\n");
    return;
}

    printf("\nPatient records saved successfully!\n");
    logAction("Patient records saved");
}
void loadPatients(Patient **head)
{
    FILE *file = fopen("data/Patients.dat", "rb");

    if (file == NULL)
    {
        printf("\nNo saved patient records found!\n");
        return;
    }

    PatientRecord record;

    while (fread(&record, sizeof(PatientRecord), 1, file) == 1)
    {
        if (ferror(file))
{
    printf("\nError reading patient records!\n");
    fclose(file);
    return;
}
            int exists = 0;
    Patient *current = *head;

    while (current != NULL)
    {
        if (current->id == record.id)
        {
            exists = 1;
            break;
        }

        current = current->next;
    }

    if (exists)
    {
        continue;
    }
        Patient *newPatient = malloc(sizeof(Patient));

        if (newPatient == NULL)
        {
            printf("\nMemory allocation failed!\n");
            fclose(file);
            return;
        }

        newPatient->id = record.id;
        strcpy(newPatient->name, record.name);
        newPatient->age = record.age;

        strcpy(newPatient->soundLevels, record.soundLevels);
        strcpy(newPatient->brainActivity, record.brainActivity);
        strcpy(newPatient->symptoms, record.symptoms);
        newPatient->cbtSessions = record.cbtSessions;
        newPatient->mindfulnessSessions = record.mindfulnessSessions;
        newPatient->soundTherapySessions = record.soundTherapySessions;

        strcpy(newPatient->medications, record.medications);

        newPatient->next = NULL;

        if (*head == NULL)
        {
            *head = newPatient;
        }
        else
        {
            Patient *current = *head;

            while (current->next != NULL)
            {
                current = current->next;
            }

            current->next = newPatient;
        }
    }

    fclose(file);

    printf("\nPatient records loaded successfully!\n");
    logAction("Patient records loaded");
}
void logAction(const char *action)
{
    FILE *file = fopen("logs/Log.txt", "a");

    if (file == NULL)
    {
        printf("\nError opening log file!\n");
        return;
    }

    time_t currentTime;
    time(&currentTime);

    fprintf(file, "%s: %s\n", strtok(ctime(&currentTime), "\n"), action);
    fclose(file);
    writeToFIFO(action);
}
void generateReport(Patient *head)
{
    int searchID;
    Patient *current = head;

    if (current == NULL)
    {
        printf("\nNo patients available!\n");
        return;
    }

    printf("\nEnter Patient ID for report: ");
    scanf("%d", &searchID);

    // Search for the patient
    while (current != NULL && current->id != searchID)
    {
        current = current->next;
    }

    if (current == NULL)
    {
        printf("\nPatient not found!\n");
        return;
    }

    FILE *file = fopen("reports/Report.txt", "w");

    if (file == NULL)
    {
        printf("\nError creating report!\n");
        return;
    }

    fprintf(file, "================================\n");
    fprintf(file, "          PATIENT REPORT        \n");
    fprintf(file, "================================\n\n");

    fprintf(file, "Patient ID: %d\n", current->id);
    fprintf(file, "Patient Name: %s\n", current->name);
    fprintf(file, "Patient Age: %d\n\n", current->age);

    fprintf(file, "THERAPY PROGRESS\n");
    fprintf(file, "CBT Sessions: %d\n", current->cbtSessions);
    fprintf(file, "Mindfulness Sessions: %d\n", current->mindfulnessSessions);
    fprintf(file, "Sound Therapy Sessions: %d\n", current->soundTherapySessions);

    fprintf(file, "\n================================\n");

    fclose(file);

    logAction("Patient report generated");

    printf("\nPatient report generated successfully!\n");
}
void addReminder(Patient *head)
{
    int searchID;
    Patient *current = head;

    char date[20];
    char appointmentTime[20];
    char details[200];

    if (head == NULL)
    {
        printf("\nNo patients available!\n");
        return;
    }

    printf("\nEnter Patient ID: ");
    scanf("%d", &searchID);

    while (current != NULL && current->id != searchID)
    {
        current = current->next;
    }

    if (current == NULL)
    {
        printf("\nPatient not found!\n");
        return;
    }

    printf("\nPatient Found: %s\n", current->name);

    printf("\nEnter Appointment Date (YYYY-MM-DD): ");
    scanf(" %19[^\n]", date);

    printf("Enter Appointment Time: ");
    scanf(" %19[^\n]", appointmentTime);

    printf("Enter Appointment Details: ");
    scanf(" %199[^\n]", details);

    FILE *file = fopen("data/Reminders.txt", "a");

    if (file == NULL)
    {
        printf("\nError opening reminder file!\n");
        return;
    }

    fprintf(file, "================================\n");
    fprintf(file, "APPOINTMENT REMINDER\n");
    fprintf(file, "================================\n");
    fprintf(file, "Patient ID: %d\n", current->id);
    fprintf(file, "Patient Name: %s\n", current->name);
    fprintf(file, "Date: %s\n", date);
    fprintf(file, "Time: %s\n", appointmentTime);
    fprintf(file, "Details: %s\n", details);
    fprintf(file, "================================\n\n");

    fclose(file);

    logAction("Appointment reminder added");

    printf("\nAppointment reminder added successfully!\n");
}
void displayReminders(void)
{
    FILE *file = fopen("data/Reminders.txt", "r");

    if (file == NULL)
    {
        printf("\nNo reminders found!\n");
        return;
    }

    char line[300];

    printf("\n========== APPOINTMENT REMINDERS ==========\n");

    while (fgets(line, sizeof(line), file) != NULL)
    {
        printf("%s", line);
    }

    fclose(file);
}

void filterPatients(Patient *head)
{
    char criteria[50];
    char value[200];
    int ageValue;
    int found = 0;

    Patient *current = head;

    if (current == NULL)
    {
        printf("\nNo patients available to filter!\n");
        return;
    }

    printf("\nEnter criteria (age/sound levels/brain activity/symptoms): ");
    scanf(" %49[^\n]", criteria);

    printf("Enter value: ");
    scanf(" %199[^\n]", value);

    if (strcmp(criteria, "age") == 0)
    {
        ageValue = atoi(value);

        printf("\nPatients with age > %d:\n", ageValue);

        while (current != NULL)
        {
            if (current->age > ageValue)
            {
                printf("\nPatient ID: %d", current->id);
                printf("\nPatient Name: %s", current->name);
                printf("\nPatient Age: %d\n", current->age);
                found = 1;
            }

            current = current->next;
        }
    }
    else if (strcmp(criteria, "sound levels") == 0)
    {
        while (current != NULL)
        {
            if (strcmp(current->soundLevels, value) == 0)
            {
                printf("\nPatient ID: %d", current->id);
                printf("\nPatient Name: %s", current->name);
                printf("\nSound Levels: %s\n", current->soundLevels);
                found = 1;
            }

            current = current->next;
        }
    }
    else if (strcmp(criteria, "brain activity") == 0)
    {
        while (current != NULL)
        {
            if (strcmp(current->brainActivity, value) == 0)
            {
                printf("\nPatient ID: %d", current->id);
                printf("\nPatient Name: %s", current->name);
                printf("\nBrain Activity: %s\n", current->brainActivity);
                found = 1;
            }

            current = current->next;
        }
    }
    else if (strcmp(criteria, "symptoms") == 0)
    {
        while (current != NULL)
        {
            if (strstr(current->symptoms, value) != NULL)
            {
                printf("\nPatient ID: %d", current->id);
                printf("\nPatient Name: %s", current->name);
                printf("\nSymptoms: %s\n", current->symptoms);
                found = 1;
            }

            current = current->next;
        }
    }
    else
    {
        printf("\nInvalid filtering criteria!\n");
        return;
    }

    if (!found)
    {
        printf("\nNo matching patients found!\n");
    }
}

void authenticateUser(void)
{
    char username[50];
    char password[50];

    printf("\n========== USER AUTHENTICATION ==========\n");

    printf("Enter Username: ");
    scanf(" %49s", username);

    printf("Enter Password: ");
    scanf(" %49s", password);

    if (strcmp(username, "admin") == 0 &&
        strcmp(password, "1234") == 0)
    {
        printf("\nAuthentication Successful!\n");
        logAction("User authenticated successfully");
    }
    else
    {
        printf("\nInvalid Username or Password!\n");
        logAction("Failed authentication attempt");
    }


}

void displayLogs(void)
{
    FILE *file;
    char line[300];

    file = fopen("logs/Log.txt", "r");

    if (file == NULL)
    {
        printf("\nUnable to open activity log!\n");
        return;
    }

    printf("\n========== ACTIVITY LOG ==========\n");

    while (fgets(line, sizeof(line), file) != NULL)
    {
        printf("%s", line);
    }

    fclose(file);
}

void createFIFO(void)
{
    if (mkfifo(FIFO_PATH, 0666) == -1)
    {
        if (errno == EEXIST)
        {
            printf("FIFO already exists.\n");
        }
        else
        {
            perror("FIFO creation failed");
        }
    }
    else
    {
        printf("FIFO created successfully!\n");
    }
}
void writeToFIFO(const char *message)
{
    int fd = open(FIFO_PATH, O_WRONLY);

    if (fd == -1)
    {
        perror("Unable to open FIFO for writing");
        return;
    }

    ssize_t bytesWritten = write(fd, message, strlen(message) + 1);

    if (bytesWritten == -1)
    {
        perror("FIFO writing failed");
    }
    else if (bytesWritten != (ssize_t)(strlen(message) + 1))
    {
        printf("\nIncomplete message written to FIFO!\n");
    }

    close(fd);
}

void *readFromFIFO(void *arg)
{
    char buffer[256];

    while (1)
    {
        int fd = open(FIFO_PATH, O_RDONLY);

        if (fd == -1)
        {
            perror("Unable to open FIFO");
            return NULL;
        }

        while (1)
        {
            ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);

            if (bytesRead > 0)
            {
                buffer[bytesRead] = '\0';
                printf("\nFIFO Message Received: %s\n", buffer);
            }
            else if (bytesRead == 0)
            {
                break;
            }
            else
            {
                perror("FIFO reading failed");
                break;
            }
        }

        close(fd);
    }

    return NULL;
}

void *sessionThreadFunc(void *arg)
{
    Patient *patient = (Patient *)arg;

    printf("\nManaging session for patient: %s\n", patient->name);

    sleep(2);

    printf("Session ended for patient: %s\n", patient->name);

    pthread_exit(NULL);
}
void startSessionManagement(Patient *patient)
{
    pthread_t thread;

    int result = pthread_create(&thread, NULL, sessionThreadFunc, (void *)patient);

    if (result != 0)
    {
        printf("\nError creating therapy session thread!\n");
        return;
    }

    pthread_detach(thread);
}