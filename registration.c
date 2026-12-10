
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Complaint {
    int id;
    char name[50];
    char description[200];
    char status[30];
};

// Function to register complaint
void registerComplaint() {
    struct Complaint c;
    FILE *fp;
    int id = 1001;
    char line[400];

    fp = fopen("complaints.txt", "a+");

    if (fp == NULL) {
        printf("\nFile cannot be opened!\n");
        return;
    }

    rewind(fp);

    while (fgets(line, sizeof(line), fp)) {
        int oldID;
        if (sscanf(line, "%d|", &oldID) == 1) {
            if (oldID >= id)
                id = oldID + 1;
        }
    }

    c.id = id;

    printf("\nEnter Your Name: ");
    scanf(" %49[^\n]", c.name);

    printf("Enter Complaint Description: ");
    scanf(" %199[^\n]", c.description);

    strcpy(c.status, "Pending");

    fprintf(fp, "%d|%s|%s|%s\n",
            c.id, c.name, c.description, c.status);

    fclose(fp);

    printf("\nComplaint Registered Successfully!\n");
    printf("Your Complaint ID: %d\n", c.id);
}

// Function to view all complaints
void viewComplaints() {
    FILE *fp;
    char line[400];
    struct Complaint c;
    int count = 0;

    fp = fopen("complaints.txt", "r");

    if (fp == NULL) {
        printf("\nNo complaints found!\n");
        return;
    }

    printf("\n========== ALL COMPLAINTS ==========\n");

    while (fgets(line, sizeof(line), fp) != NULL) {

        if (sscanf(line, "%d|%49[^|]|%199[^|]|%29[^\n]",
                   &c.id, c.name,
                   c.description, c.status) == 4) {

            printf("\nComplaint ID: %d\n", c.id);
            printf("Name: %s\n", c.name);
            printf("Description: %s\n", c.description);
            printf("Status: %s\n", c.status);

            count++;
        }
    }

    if (count == 0) {
        printf("\nNo valid complaints available!\n");
    }

    printf("\n====================================\n");

    fclose(fp);
}

// Function to check complaint status
void checkStatus() {
    FILE *fp;
    char line[400];
    struct Complaint c;
    int searchID, found = 0;

    fp = fopen("complaints.txt", "r");

    if (fp == NULL) {
        printf("\nNo complaints found!\n");
        return;
    }

    printf("\nEnter Complaint ID: ");
    scanf("%d", &searchID);

    while (fgets(line, sizeof(line), fp) != NULL) {

        if (sscanf(line, "%d|%49[^|]|%199[^|]|%29[^\n]",
                   &c.id, c.name,
                   c.description, c.status) == 4) {

            if (c.id == searchID) {
                printf("\nComplaint ID: %d\n", c.id);
                printf("Name: %s\n", c.name);
                printf("Description: %s\n", c.description);
                printf("Status: %s\n", c.status);

                found = 1;
                break;
            }
        }
    }

    if (!found) {
        printf("\nComplaint ID Not Found!\n");
    }

    fclose(fp);
}

// Function to update complaint status
void updateStatus() {
    FILE *fp, *temp;
    char line[400];
    struct Complaint c;
    int searchID, choice, found = 0;
    char newStatus[30];

    fp = fopen("complaints.txt", "r");

    if (fp == NULL) {
        printf("\nNo complaints found!\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    if (temp == NULL) {
        printf("\nFile error!\n");
        fclose(fp);
        return;
    }

    printf("\nEnter Complaint ID: ");
    scanf("%d", &searchID);

    printf("\n1. Pending");
    printf("\n2. In Progress");
    printf("\n3. Resolved");
    printf("\nSelect New Status: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            strcpy(newStatus, "Pending");
            break;

        case 2:
            strcpy(newStatus, "In Progress");
            break;

        case 3:
            strcpy(newStatus, "Resolved");
            break;

        default:
            printf("\nInvalid Choice!\n");
            fclose(fp);
            fclose(temp);
            remove("temp.txt");
            return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {

        if (sscanf(line, "%d|%49[^|]|%199[^|]|%29[^\n]",
                   &c.id, c.name,
                   c.description, c.status) == 4) {

            if (c.id == searchID) {
                strcpy(c.status, newStatus);
                found = 1;
            }

            fprintf(temp, "%d|%s|%s|%s\n",
                    c.id, c.name,
                    c.description, c.status);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        if (remove("complaints.txt") == 0 &&
            rename("temp.txt", "complaints.txt") == 0) {
            printf("\nComplaint Status Updated Successfully!\n");
        } else {
            printf("\nError updating file!\n");
        }
    } else {
        remove("temp.txt");
        printf("\nComplaint ID Not Found!\n");
    }
}

// Main Function
int main() {
    int choice;

    while (1) {

        printf("\n====================================");
        printf("\n  DIGITAL COMPLAINT REGISTRATION");
        printf("\n====================================");

        printf("\n1. Register Complaint");
        printf("\n2. View All Complaints");
        printf("\n3. Check Complaint Status");
        printf("\n4. Update Complaint Status");
        printf("\n5. Exit");

        printf("\n\nEnter Your Choice: ");
        fflush(stdout);

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice) {

            case 1:
                registerComplaint();
                break;

            case 2:
                printf("\nDisplaying All Complaints...\n");
                viewComplaints();
                break;

            case 3:
                checkStatus();
                break;

            case 4:
                updateStatus();
                break;

            case 5:
                printf("\nThank You for Using Our System!\n");
                return 0;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }
    }

    return 0;
}
