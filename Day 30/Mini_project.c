#include <stdio.h>
#include <string.h>

#define MAX 100

int ids[MAX]; 
char names[MAX][50];
int ages[MAX];
char genders[MAX][10];
char diseases[MAX][50];
char doctors[MAX][50];
char wards[MAX][20];
int status[MAX]; 

int totalPatients = 0;
int nextIdCounter = 1; 

int registerPatient();
int viewPatients();
int searchPatient();
int managePatientDetails();
int managePatientStatus();
int hospitalSummary();

int main() 
{
    int choice;
    int runFlag = 1; 

    while (runFlag == 1) 
    {
        printf("\n----------------------------------------\n");
        printf("      HOSPITAL MANAGEMENT SYSTEM\n");
        printf("----------------------------------------\n");
        printf("1. Register Patient\n");
        printf("2. View Patients\n");
        printf("3. Search Patient\n");
        printf("4. Manage Patient Details\n");
        printf("5. Manage Patient Status\n");
        printf("6. Hospital Summary\n");
        printf("7. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter Your Choice : ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1: runFlag = registerPatient(); break;
            case 2: runFlag = viewPatients(); break;
            case 3: runFlag = searchPatient(); break;
            case 4: runFlag = managePatientDetails(); break;
            case 5: runFlag = managePatientStatus(); break;
            case 6: runFlag = hospitalSummary(); break;
            case 7: runFlag = 0; break; 
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    printf("\n----------------------------------------\n");
    printf("Thank you for using\nHospital Management System.\n\nThanks for visiting!\nHave a great day ahead!\n");
    printf("----------------------------------------\n");

    return 0;
}

int registerPatient() 
{
    char choice;
    int subChoice, selection;

    do 
    {
        if (totalPatients >= MAX) 
        {
            printf("Hospital capacity full!\n");
            return 1; 
        }

        ids[totalPatients] = nextIdCounter++;
        printf("\nAllotted Patient ID : H%03d\n", ids[totalPatients]);

        printf("Enter Patient Name  : "); 
        scanf(" %[^\n]s", names[totalPatients]);
        printf("Enter Age           : ");          
        scanf("%d", &ages[totalPatients]);
        
        printf("Select Gender:\n 1. Male\n 2. Female\n 3. Other\nEnter Choice: ");
        scanf("%d", &selection);
        if (selection == 1) strcpy(genders[totalPatients], "Male");
        else if (selection == 2) strcpy(genders[totalPatients], "Female");
        else strcpy(genders[totalPatients], "Other");

        printf("Enter Disease       : ");      
        scanf(" %[^\n]s", diseases[totalPatients]);
        
        printf("Select Doctor:\n 1. Dr. Sharma\n 2. Dr. Verma\n 3. Dr. Singh\n 4. Dr. Mishra\n 5. Dr. Gupta\nEnter Choice: ");
        scanf("%d", &selection);
        if (selection == 1) strcpy(doctors[totalPatients], "Dr. Sharma");
        else if (selection == 2) strcpy(doctors[totalPatients], "Dr. Verma");
        else if (selection == 3) strcpy(doctors[totalPatients], "Dr. Singh");
        else if (selection == 4) strcpy(doctors[totalPatients], "Dr. Mishra");
        else strcpy(doctors[totalPatients], "Dr. Gupta");

        printf("Select Ward:\n 1. General\n 2. ICU\n 3. OPD\n 4. Emergency\n 5. Special Ward\nEnter Choice: ");
        scanf("%d", &selection);
        if (selection == 1) strcpy(wards[totalPatients], "General");
        else if (selection == 2) strcpy(wards[totalPatients], "ICU");
        else if (selection == 3) strcpy(wards[totalPatients], "OPD");
        else if (selection == 4) strcpy(wards[totalPatients], "Emergency");
        else strcpy(wards[totalPatients], "Special");

        status[totalPatients] = 1; 
        totalPatients++;

        printf("\n----------------------------------------\n");
        printf("Patients registered successfully.\n");
        printf("Total Registered Patients : %d\n", totalPatients);
        printf("----------------------------------------\n");

        printf("Do you want to register another patient? (y/n) : ");
        scanf(" %c", &choice);

    } 
    while (choice == 'y' || choice == 'Y');

    printf("\nDo you want to view all registered patients?\n1. Yes\n2. No\nEnter Choice : ");
    scanf("%d", &subChoice);
    if (subChoice == 1) 
    {
        return viewPatients();
    } 
    else 
    {
        printf("\n----------------------------------------\n");
        printf("1. Return to Main Menu\n2. Exit\nEnter Choice : ");
        scanf("%d", &subChoice);
        if (subChoice == 2) return 0; 
    }
    return 1;
}

int viewPatients() 
{
    int subChoice;
    if (totalPatients == 0) 
    {
        printf("\nNo patient records available.\n");
        return 1;
    }

    printf("\n%-7s %-15s %-5s %-8s %-15s %-15s %-12s %-10s\n", "ID", "Name", "Age", "Gender", "Disease", "Doctor", "Ward", "Status");
    printf("---------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < totalPatients; i++) 
    {
        printf("H%03d   %-15s %-5d %-8s %-15s %-15s %-12s %-10s\n", 
               ids[i], names[i], ages[i], genders[i], diseases[i], doctors[i], wards[i], 
               (status[i] == 1) ? "Admitted" : "Discharged");
    }

    printf("\n----------------------------------------\nWhat would you like to do?\n\n1. Search Patient\n2. Return to Main Menu\n3. Exit\n\nEnter Choice : ");
    scanf("%d", &subChoice);
    if (subChoice == 1) 
    return searchPatient();
    else if (subChoice == 3) 
    return 0;
    
    return 1;
}

int searchPatient() 
{
    int searchType, sId, found = -1, subChoice;
    char sName[50];

    printf("\n----------------------------------------\nSearch Patient By\n\n1. Patient ID\n2. Patient Name\n\nEnter Choice : ");
    scanf("%d", &searchType);

    if (searchType == 1) 
    {
        printf("Enter Patient ID Numeric Part (e.g., for H001 enter 1): H");
        scanf("%d", &sId);
        for (int i = 0; i < totalPatients; i++) 
        {
            if (ids[i] == sId) { found = i; break; }
        }
    } 
    else if (searchType == 2) 
    {
        printf("Enter Patient Name : ");
        scanf(" %[^\n]s", sName);
        for (int i = 0; i < totalPatients; i++) 
        {
            if (strcmp(names[i], sName) == 0) 
            { 
              found = i; break; 
            }
        }
    }

    if (found != -1) 
    {
        printf("\n----------------------------------------\n      Patient Details\n----------------------------------------\n");
        printf("Patient ID   : H%03d\n", ids[found]);
        printf("Patient Name : %s\n", names[found]);
        printf("Age          : %d\n", ages[found]);
        printf("Gender       : %s\n", genders[found]);
        printf("Disease      : %s\n", diseases[found]);
        printf("Doctor       : %s\n", doctors[found]);
        printf("Ward         : %s\n", wards[found]);
        printf("Status       : %s\n", (status[found] == 1) ? "Admitted" : "Discharged");
        
        printf("\n----------------------------------------\nWhat would you like to do?\n\n1. Manage Patient Details\n2. Manage Patient Status\n3. Return to Main Menu\n4. Exit\n\nEnter Choice : ");
        scanf("%d", &subChoice);
        if (subChoice == 1) 
        return managePatientDetails();
        else if (subChoice == 2) 
        return managePatientStatus();
        else if (subChoice == 4) 
        return 0;
    } 
    else 
    {
        printf("\nPatient record not found.\n");
    }
    return 1;
}

int managePatientDetails() 
{
    int sId, found = -1, updateChoice, subChoice, selection;
    printf("\nEnter Patient ID Numeric Part (e.g., 1 for H001): H");
    scanf("%d", &sId);

    for (int i = 0; i < totalPatients; i++) 
    {
        if (ids[i] == sId) { found = i; break; }
    }

    if (found == -1) 
    {
        printf("Patient not found.\n");
        return 1;
    }

    printf("\n----------------------------------------\nWhat do you want to update?\n\n1. Name\n2. Age\n3. Gender\n4. Disease\n5. Doctor\n6. Ward\n7. Update All Details\n8. Return to Main Menu\n\nEnter Choice : ");
    scanf("%d", &updateChoice);

    switch (updateChoice) 
    {
        case 1: 
            printf("Enter New Name: "); 
            scanf(" %[^\n]s", names[found]); 
            break;
        case 2: 
            printf("Enter New Age: "); 
            scanf("%d", &ages[found]); 
            break;
        case 3: 
            printf("Select New Gender:\n 1. Male\n 2. Female\n 3. Other\nEnter Choice: ");
            scanf("%d", &selection);
            if (selection == 1) 
            strcpy(genders[found], "Male");
            else if (selection == 2) 
            strcpy(genders[found], "Female");
            else 
            strcpy(genders[found], "Other");
            break;
        case 4: 
            printf("Enter New Disease: "); 
            scanf(" %[^\n]s", diseases[found]); 
            break;
        case 5: 
            printf("Select New Doctor:\n 1. Dr. Sharma\n 2. Dr. Verma\n 3. Dr. Singh\n 4. Dr. Mishra\n 5. Dr. Gupta\nEnter Choice: ");
            scanf("%d", &selection);
            if (selection == 1) 
            strcpy(doctors[found], "Dr. Sharma");
            else if (selection == 2) 
            strcpy(doctors[found], "Dr. Verma");
            else if (selection == 3) 
            strcpy(doctors[found], "Dr. Singh");
            else if (selection == 4) 
            strcpy(doctors[found], "Dr. Mishra");
            else 
            strcpy(doctors[found], "Dr. Gupta");
            break;
        case 6: 
            printf("Select New Ward:\n 1. General\n 2. ICU\n 3. OPD\n 4. Emergency\n 5. Special Ward\nEnter Choice: ");
            scanf("%d", &selection);
            if (selection == 1) 
            strcpy(wards[found], "General");
            else if (selection == 2) 
            strcpy(wards[found], "ICU");
            else if (selection == 3) 
            strcpy(wards[found], "OPD");
            else if (selection == 4) 
            strcpy(wards[found], "Emergency");
            else 
            strcpy(wards[found], "Special");
            break;
        case 7:
            printf("Enter New Name: "); 
            scanf(" %[^\n]s", names[found]);
            printf("Enter New Age: "); 
            scanf("%d", &ages[found]);
            
            printf("Select New Gender:\n 1. Male\n 2. Female\n 3. Other\nEnter Choice: ");
            scanf("%d", &selection);
            if (selection == 1) 
            strcpy(genders[found], "Male");
            else if (selection == 2) 
            strcpy(genders[found], "Female");
            else 
            strcpy(genders[found], "Other");
            
            printf("Enter New Disease: "); 
            scanf(" %[^\n]s", diseases[found]);
            
            printf("Select New Doctor:\n 1. Dr. Sharma\n 2. Dr. Verma\n 3. Dr. Singh\n 4. Dr. Mishra\n 5. Dr. Gupta\nEnter Choice: ");
            scanf("%d", &selection);
            if (selection == 1) 
            strcpy(doctors[found], "Dr. Sharma");
            else if (selection == 2) 
            strcpy(doctors[found], "Dr. Verma");
            else if (selection == 3) 
            strcpy(doctors[found], "Dr. Singh");
            else if (selection == 4) 
            strcpy(doctors[found], "Dr. Mishra");
            else 
            strcpy(doctors[found], "Dr. Gupta");
            
            printf("Select New Ward:\n 1. General\n 2. ICU\n 3. OPD\n 4. Emergency\n 5. Special Ward\nEnter Choice: ");
            scanf("%d", &selection);
            if (selection == 1) 
            strcpy(wards[found], "General");
            else if (selection == 2) 
            strcpy(wards[found], "ICU");
            else if (selection == 3) 
            strcpy(wards[found], "OPD");
            else if (selection == 4) 
            strcpy(wards[found], "Emergency");
            else
            strcpy(wards[found], "Special");
            break;
        default: return 1;
    }

    printf("\n----------------------------------------\nPatient details updated successfully.\n----------------------------------------\n");
    printf("1. View Updated Details\n2. Return to Main Menu\n3. Exit\n\nEnter Choice : ");
    scanf("%d", &subChoice);
    if (subChoice == 1) 
    {
        printf("\nUpdated Details -> ID: H%03d | Name: %s | Age: %d | Gender: %s | Doctor: %s | Ward: %s\n", 
               ids[found], names[found], ages[found], genders[found], doctors[found], wards[found]);
    } 
    else if (subChoice == 3) 
    return 0;
    
    return 1;
}

int managePatientStatus() 
{
    int sId, found = -1, newStatus, subChoice;
    printf("\nEnter Patient ID Numeric Part (e.g., 1 for H001): H");
    scanf("%d", &sId);

    for (int i = 0; i < totalPatients; i++) 
    {
        if (ids[i] == sId) { found = i; break; }
    }

    if (found == -1) 
    {
        printf("Patient not found.\n");
        return 1;
    }

    printf("Current Status : %s\n", (status[found] == 1) ? "Admitted" : "Discharged");
    printf("\n----------------------------------------\nSelect New Status\n\n1. Admitted\n2. Discharged\n\nEnter Choice : ");
    scanf("%d", &newStatus);

    if (newStatus == 1 || newStatus == 2) 
    {
        status[found] = newStatus;
        printf("\n----------------------------------------\nPatient status updated successfully.\n----------------------------------------\n");
    }

    printf("1. View Patient Details\n2. Return to Main Menu\n3. Exit\n\nEnter Choice : ");
    scanf("%d", &subChoice);
    if (subChoice == 1) 
    {
        printf("\nPatient: %s | Current Status: %s\n", names[found], (status[found] == 1) ? "Admitted" : "Discharged");
    } else if (subChoice == 3) return 0;
    
    return 1;
}

int hospitalSummary() 
{
    int admittedCount = 0, dischargedCount = 0, subChoice;
    for (int i = 0; i < totalPatients; i++) 
    {
        if (status[i] == 1)
         admittedCount++;
        else if (status[i] == 2)
         dischargedCount++;
    }

    printf("\n----------------------------------------\n        HOSPITAL SUMMARY\n----------------------------------------\n");
    printf("Total Patients      : %d\n", totalPatients);
    printf("Admitted Patients   : %d\n", admittedCount);
    printf("Discharged Patients : %d\n", dischargedCount);
    printf("----------------------------------------\n");

    printf("1. View Patients\n2. Return to Main Menu\n3. Exit\n\nEnter Choice : ");
    scanf("%d", &subChoice);
    if (subChoice == 1)
     return viewPatients();
    else if (subChoice == 3) 
    return 0;
    
    return 1;
}

