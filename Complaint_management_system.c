#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPLAINTS 100

typedef struct
{
    int id;
    char userName[50];
    char category[50];
    char description[200];
    char status[20];
    char assignedTo[50];
    char timestamp[30];
} Complaint;

Complaint complaints[MAX_COMPLAINTS];
int complaintCount = 0;

// Function declarations
int adminLogin();
void fileComplaint();
void viewUserComplaint();
void viewAllComplaints();
void searchComplaint();
void updateComplaintStatus();
void assignComplaint();
void deleteComplaintAdmin();
void saveComplaintsToTextFile();
void loadComplaintsFromTextFile();
void clearScreen();
void getCurrentTimeString(char *buffer, int size);
void flushInputBuffer();

int main()
{
    int choice;
    loadComplaintsFromTextFile();

    while (1)
    {
        clearScreen();
        printf("=== Complaint Management System ===\n");
        printf("1. File a Complaint\n");
        printf("2. View Complaint by ID\n");
        printf("3. Admin Login\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        flushInputBuffer();

        switch (choice)
        {
        case 1:
            fileComplaint();
            break;
        case 2:
            viewUserComplaint();
            break;
        case 3:
            if (adminLogin())
            {
                int adminChoice;
                while (1)
                {
                    clearScreen();
                    printf("=== Admin Menu ===\n");
                    printf("1. View All Complaints\n");
                    printf("2. Search Complaint by ID\n");
                    printf("3. Update Complaint Status\n");
                    printf("4. Assign Complaint\n");
                    printf("5. Delete Complaint\n");
                    printf("6. Logout\n");
                    printf("Enter your choice: ");
                    scanf("%d", &adminChoice);
                    flushInputBuffer();

                    switch (adminChoice)
                    {
                    case 1:
                        viewAllComplaints();
                        break;
                    case 2:
                        searchComplaint();
                        break;
                    case 3:
                        updateComplaintStatus();
                        break;
                    case 4:
                        assignComplaint();
                        break;
                    case 5:
                        deleteComplaintAdmin();
                        break;
                    case 6:
                        goto logout;
                    default:
                        printf("Invalid choice!\nPress Enter to continue...");
                        getchar();
                    }
                }
            logout:
                printf("Logged out successfully.\nPress Enter to continue...");
                getchar();
            }
            else
            {
                printf("Invalid Admin ID or Password.\nPress Enter to continue...");
                getchar();
            }
            break;
        case 4:
            saveComplaintsToTextFile();
            printf("Exiting program...\n");
            exit(0);
        default:
            printf("Invalid choice! Press Enter to continue...");
            getchar();
        }
    }
    return 0;
}

// Flush input buffer
void flushInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

// Clear terminal screen
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Get current timestamp string
void getCurrentTimeString(char *buffer, int size)
{
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

// Admin login
int adminLogin()
{
    char adminId[20], password[20];
    clearScreen();
    printf("--- Admin Login ---\n");
    printf("Enter Admin ID: ");
    scanf("%s", adminId);
    printf("Enter Password: ");
    scanf("%s", password);
    flushInputBuffer();
    return (strcmp(adminId, "group15") == 0 && strcmp(password, "tas15") == 0);
}

// File a new complaint (user)
void fileComplaint()
{
    clearScreen();
    if (complaintCount >= MAX_COMPLAINTS)
    {
        printf("Complaint storage full! Cannot add more.\nPress Enter to continue...");
        getchar();
        return;
    }

    Complaint c;
    c.id = (complaintCount > 0) ? complaints[complaintCount - 1].id + 1 : 1;

    printf("Enter your name: ");
    fgets(c.userName, 50, stdin);
    strtok(c.userName, "\n");

    printf("Enter complaint category (e.g., Maintenance, Billing, etc.): ");
    fgets(c.category, 50, stdin);
    strtok(c.category, "\n");

    printf("Enter complaint description: ");
    fgets(c.description, 200, stdin);
    strtok(c.description, "\n");

    strcpy(c.status, "Pending");
    strcpy(c.assignedTo, "Not Assigned");
    getCurrentTimeString(c.timestamp, 30);

    complaints[complaintCount++] = c;
    saveComplaintsToTextFile();

    printf("\nComplaint filed successfully!\nYour Complaint ID is: %d\n", c.id);
    printf("Press Enter to continue...");
    getchar();
}

// View complaint by ID (user)
void viewUserComplaint()
{
    clearScreen();
    int id, found = 0;

    printf("Enter your Complaint ID: ");
    scanf("%d", &id);
    flushInputBuffer();

    for (int i = 0; i < complaintCount; i++)
    {
        if (complaints[i].id == id)
        {
            printf("--- Complaint Details ---\n");
            printf("ID: %d\n", complaints[i].id);
            printf("User: %s\n", complaints[i].userName);
            printf("Category: %s\n", complaints[i].category);
            printf("Description: %s\n", complaints[i].description);
            printf("Status: %s\n", complaints[i].status);
            printf("Assigned To: %s\n", complaints[i].assignedTo);
            printf("Timestamp: %s\n", complaints[i].timestamp);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Complaint ID not found.\n");

    printf("Press Enter to continue...");
    getchar();
}

// View all complaints (admin)
void viewAllComplaints()
{
    clearScreen();
    if (complaintCount == 0)
    {
        printf("No complaints recorded.\nPress Enter to continue...");
        getchar();
        return;
    }

    printf("--- All Complaints ---\n");
    for (int i = 0; i < complaintCount; i++)
    {
        printf("ID: %d\n", complaints[i].id);
        printf("User: %s\n", complaints[i].userName);
        printf("Category: %s\n", complaints[i].category);
        printf("Description: %s\n", complaints[i].description);
        printf("Status: %s\n", complaints[i].status);
        printf("Assigned To: %s\n", complaints[i].assignedTo);
        printf("Timestamp: %s\n", complaints[i].timestamp);
        printf("----------------------------------\n");
    }
    printf("Press Enter to continue...");
    getchar();
}

// Search complaint by ID (admin)
void searchComplaint()
{
    clearScreen();
    int id, found = 0;
    printf("Enter Complaint ID to search: ");
    scanf("%d", &id);
    flushInputBuffer();

    for (int i = 0; i < complaintCount; i++)
    {
        if (complaints[i].id == id)
        {
            printf("--- Complaint Found ---\n");
            printf("ID: %d\n", complaints[i].id);
            printf("User: %s\n", complaints[i].userName);
            printf("Category: %s\n", complaints[i].category);
            printf("Description: %s\n", complaints[i].description);
            printf("Status: %s\n", complaints[i].status);
            printf("Assigned To: %s\n", complaints[i].assignedTo);
            printf("Timestamp: %s\n", complaints[i].timestamp);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Complaint ID not found.\n");

    printf("Press Enter to continue...");
    getchar();
}

// Update complaint status (admin)
void updateComplaintStatus()
{
    clearScreen();
    int id, found = 0;
    char newStatus[20];

    printf("Enter Complaint ID to update status: ");
    scanf("%d", &id);
    flushInputBuffer();

    for (int i = 0; i < complaintCount; i++)
    {
        if (complaints[i].id == id)
        {
            printf("Current Status: %s\n", complaints[i].status);
            printf("Enter New Status (Pending/InProgress/Resolved): ");
            fgets(newStatus, 20, stdin);
            strtok(newStatus, "\n");
            strcpy(complaints[i].status, newStatus);
            printf("Status updated successfully!\n");
            found = 1;
            saveComplaintsToTextFile();
            break;
        }
    }

    if (!found)
        printf("Complaint ID not found.\n");

    printf("Press Enter to continue...");
    getchar();
}

// Assign complaint (admin)
void assignComplaint()
{
    clearScreen();
    int id, found = 0;
    char team[50];

    printf("Enter Complaint ID to assign: ");
    scanf("%d", &id);
    flushInputBuffer();

    for (int i = 0; i < complaintCount; i++)
    {
        if (complaints[i].id == id)
        {
            printf("Enter technician/team name to assign: ");
            fgets(team, 50, stdin);
            strtok(team, "\n");
            strcpy(complaints[i].assignedTo, team);
            printf("Complaint assigned successfully!\n");
            found = 1;
            saveComplaintsToTextFile();
            break;
        }
    }

    if (!found)
        printf("Complaint ID not found.\n");

    printf("Press Enter to continue...");
    getchar();
}

// Delete complaint (admin only)
void deleteComplaintAdmin()
{
    clearScreen();
    int id, found = 0;

    printf("Enter Complaint ID to delete: ");
    scanf("%d", &id);
    flushInputBuffer();

    for (int i = 0; i < complaintCount; i++)
    {
        if (complaints[i].id == id)
        {
            for (int j = i; j < complaintCount - 1; j++)
                complaints[j] = complaints[j + 1];
            complaintCount--;
            found = 1;
            saveComplaintsToTextFile();
            printf("Complaint with ID %d deleted successfully by Admin!\n", id);
            break;
        }
    }

    if (!found)
        printf("Complaint ID not found.\n");

    printf("Press Enter to continue...");
    getchar();
}

// Save complaints to human-readable text file
void saveComplaintsToTextFile()
{
    FILE *fp = fopen("complaints.txt", "w");
    if (fp == NULL)
    {
        printf("Error saving data!\n");
        return;
    }

    for (int i = 0; i < complaintCount; i++)
    {
        fprintf(fp, "ID: %d\nUser: %s\nCategory: %s\nDescription: %s\nStatus: %s\nAssigned To: %s\nTimestamp: %s\n---------------------------\n",
                complaints[i].id, complaints[i].userName, complaints[i].category, complaints[i].description,
                complaints[i].status, complaints[i].assignedTo, complaints[i].timestamp);
    }

    fclose(fp);
}

// Load complaints from human-readable text file
void loadComplaintsFromTextFile()
{
    FILE *fp = fopen("complaints.txt", "r");
    if (fp == NULL)
    {
        complaintCount = 0;
        return;
    }

    complaintCount = 0;
    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL && complaintCount < MAX_COMPLAINTS)
    {
        Complaint c;

        if (sscanf(line, "ID: %d", &c.id) != 1)
            continue;

        fgets(line, sizeof(line), fp);
        sscanf(line, "User: %[^\n]", c.userName);

        fgets(line, sizeof(line), fp);
        sscanf(line, "Category: %[^\n]", c.category);

        fgets(line, sizeof(line), fp);
        sscanf(line, "Description: %[^\n]", c.description);

        fgets(line, sizeof(line), fp);
        sscanf(line, "Status: %[^\n]", c.status);

        fgets(line, sizeof(line), fp);
        sscanf(line, "Assigned To: %[^\n]", c.assignedTo);

        fgets(line, sizeof(line), fp);
        sscanf(line, "Timestamp: %[^\n]", c.timestamp);

        fgets(line, sizeof(line), fp); // skip separator

        complaints[complaintCount++] = c;
    }

    fclose(fp);
}
