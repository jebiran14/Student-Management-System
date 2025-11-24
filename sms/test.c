#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>   
 

void addData();
void showData();
void searchData();
void modifyData();
void removeData();
 
// Defining structure for student details
struct student_details {
    int sid, grade;
    char name[99], lname[99];
} s;
 
void main() {
top:
    system("CLS");
    printf("Student Management System\n");
    printf("1. Add Data\n");
    printf("2. Show all Data\n");
    printf("3. Search Data\n");
    printf("4. Modify Data\n");
    printf("5. Delete Data\n");
    printf("6. Exit\n");
    int ch;
    printf("Enter a choice (1/2/3/4/5/6): ");
    scanf(" %d", &ch);
    
    switch(ch) {
        case 1:
            addData();
            getch();
            goto top;
            break;
        case 2:
            showData();
            getch();
            goto top;
            break;
        case 3:
            searchData();
            printf("\nPress any key to continue...");
            getch();
            goto top;
            break;
        case 4:
            modifyData();
            getch();
            goto top;
            break;
        case 5:
            removeData();
            getch();
            goto top;
            break;
        case 6:
            printf("Exiting!.....");
            exit(0);
            break;
        default:
            printf("Invalid Choice!");
            break;
    }
}
 
void addData() {
    FILE *fp;
    int id;
    int duplicate = 0;
    
    printf("\nEnter student's details:\n");
    printf("Enter student id: ");
    scanf(" %d", &id);
    
    fp = fopen("record.txt", "r");
    if (fp != NULL) {
        while(fscanf(fp, "%d %s %s %d", &s.sid, s.name, s.lname, &s.grade) != EOF) {
            if (s.sid == id) {
                duplicate = 1;
                break;
            }
        }
        fclose(fp);
    }
    
    if (duplicate) {
        printf("Student having id '%d' exists! Please enter a unique id.\n", id);
        printf("Press any key to continue...");
        getch();
        return;
    }
    
    s.sid = id;
    printf("Enter first name: ");
    scanf(" %s", s.name);
    printf("Enter last name: ");
    scanf(" %s", s.lname);
    printf("Enter class: ");
    scanf(" %d", &s.grade);
    
    fp = fopen("record.txt", "a");
    if (fp == NULL) {
        printf("ERROR: File could not be opened.\n");
        exit(0);
    }
    
    fprintf(fp, "%d %s %s %d\n", s.sid, s.name, s.lname, s.grade);
    printf("\nRecord entered successfully!");
    printf("\nPress any key to continue...");
    fclose(fp);
}

 
void showData() {
    FILE *fp;
    fp = fopen("record.txt", "r");
    if(fp == NULL) {
        printf("ERROR: File could not be opened.\n");
        exit(0);
    }
    printf("\n");
    printf("+-------+-----------------+-----------------+-------+\n");
    printf("| SID   | First Name      | Last Name       | Class |\n");
    printf("+-------+-----------------+-----------------+-------+\n");
    while(fscanf(fp, "%d %s %s %d", &s.sid, s.name, s.lname, &s.grade) != EOF) {
        printf("| %-5d | %-15s | %-15s | %-5d |\n", s.sid, s.name, s.lname, s.grade);
    }
    printf("+-------+-----------------+-----------------+-------+\n");
    printf("\nPress any key to continue...");
    fclose(fp);
}
 
void searchData() {
    FILE *fp;
    fp = fopen("record.txt", "r");
    if(fp == NULL) {
        printf("ERROR: File could not be opened.\n");
        exit(0);
    }
    
    int choice;
    printf("\nSearch Options:\n");
    printf("1. Search records by initial.\n");
    printf("2. Search records by first name.\n");
    printf("3. Search records by last name.\n");
    printf("Enter a choice (1/2/3): ");
    scanf(" %d", &choice);
    
    switch(choice) {
        case 1: {
            char initial;
            int found = 0;
            printf("Enter initial (case sensitive): ");
            scanf(" %c", &initial);
            printf("\nSearching records by initial '%c':\n", initial);
            printf("+-------+-----------------+-----------------+-------+\n");
            printf("| SID   | First Name      | Last Name       | Class |\n");
            printf("+-------+-----------------+-----------------+-------+\n");
            rewind(fp); 
            while(fscanf(fp, "%d %s %s %d", &s.sid, s.name, s.lname, &s.grade) != EOF) {
                if(s.name[0] == initial) {
                    printf("| %-5d | %-15s | %-15s | %-5d |\n", s.sid, s.name, s.lname, s.grade);
                    found = 1;
                }
            }
            if(!found) {
                printf("| No record found for initial '%c'                     |\n", initial);
            }
            printf("+-------+-----------------+-----------------+-------+\n");
            break;
        }
        case 2: {
            char firstName[20];
            int found = 0;
            printf("Enter first name: ");
            scanf("%s", firstName);
            printf("\nSearching records by first name '%s':\n", firstName);
            printf("+-------+-----------------+-----------------+-------+\n");
            printf("| SID   | First Name      | Last Name       | Class |\n");
            printf("+-------+-----------------+-----------------+-------+\n");
            rewind(fp);
            while(fscanf(fp, "%d %s %s %d", &s.sid, s.name, s.lname, &s.grade) != EOF) {
                if(strcmp(s.name, firstName) == 0) {
                    printf("| %-5d | %-15s | %-15s | %-5d |\n", s.sid, s.name, s.lname, s.grade);
                    found = 1;
                }
            }
            if(!found) {
                printf("| No record found for first name '%s'                |\n", firstName);
            }
            printf("+-------+-----------------+-----------------+-------+\n");
            break;
        }
        case 3: {
            char lastName[20];
            int found = 0;
            printf("Enter last name: ");
            scanf("%s", lastName);
            printf("\nSearching records by last name '%s':\n", lastName);
            printf("+-------+-----------------+-----------------+-------+\n");
            printf("| SID   | First Name      | Last Name       | Class |\n");
            printf("+-------+-----------------+-----------------+-------+\n");
            rewind(fp);
            while(fscanf(fp, "%d %s %s %d", &s.sid, s.name, s.lname, &s.grade) != EOF) {
                if(strcmp(s.lname, lastName) == 0) {
                    printf("| %-5d | %-15s | %-15s | %-5d |\n", s.sid, s.name, s.lname, s.grade);
                    found = 1;
                }
            }
            if(!found) {
                printf("| No record found for last name '%s'                 |\n", lastName);
            }
            printf("+-------+-----------------+-----------------+-------+\n");
            break;
        }
        default:
            printf("Invalid Choice!...\n");
            break;
    }
    fclose(fp);
}
 

void modifyData() {
    FILE *fp, *temp;
    fp = fopen("record.txt", "r");
    if(fp == NULL) {
        printf("ERROR: File could not be opened.\n");
        exit(0);
    }
    temp = fopen("temp.txt", "w");
    if(temp == NULL) {
        printf("ERROR: Temporary file could not be opened.\n");
        exit(0);
    }
    int modifyId;
    int found = 0;
    printf("\nEnter student's id to modify details: ");
    scanf("%d", &modifyId);
    
    while(fscanf(fp, "%d %s %s %d", &s.sid, s.name, s.lname, &s.grade) != EOF) {
        if(s.sid == modifyId) {
            found = 1;
            printf("\nRecord Found:\n");
            printf("+-------+-----------------+-----------------+-------+\n");
            printf("| SID   | First Name      | Last Name       | Class |\n");
            printf("+-------+-----------------+-----------------+-------+\n");
            printf("| %-5d | %-15s | %-15s | %-5d |\n", s.sid, s.name, s.lname, s.grade);
            printf("+-------+-----------------+-----------------+-------+\n");
            
            printf("Enter new student id: ");
            scanf("%d", &s.sid);
            printf("Enter new first name: ");
            scanf("%s", s.name);
            printf("Enter new last name: ");
            scanf("%s", s.lname);
            printf("Enter new class: ");
            scanf("%d", &s.grade);
            
            printf("Record modified successfully.\n");
        }
        fprintf(temp, "%d %s %s %d\n", s.sid, s.name, s.lname, s.grade);
    }
    fclose(fp);
    fclose(temp);
    if(!found) {
        printf("\nRecord with id  '%d' not found.\n", modifyId);
        remove("temp.txt"); 
    } else {
        remove("record.txt");
        rename("temp.txt", "record.txt");
    }
    printf("Press any key to continue...");
}
 

void removeData() {
    FILE *fp, *temp;
    int removeId;
    int found = 0;
    fp = fopen("record.txt", "r");
    if(fp == NULL) {
        printf("ERROR: File could not be opened.\n");
        exit(0);
    }
    temp = fopen("temp.txt", "w");
    if(temp == NULL) {
        printf("ERROR: Temporary file could not be opened.\n");
        exit(0);
    }
    printf("\nEnter student id to delete: ");
    scanf("%d", &removeId);
    
    while(fscanf(fp, "%d %s %s %d", &s.sid, s.name, s.lname, &s.grade) != EOF) {
        if(s.sid == removeId) {
            found = 1;
            printf("\nDeleting the following record:\n");
            printf("+-------+-----------------+-----------------+-------+\n");
            printf("| SID   | First Name      | Last Name       | Class |\n");
            printf("+-------+-----------------+-----------------+-------+\n");
            printf("| %-5d | %-15s | %-15s | %-5d |\n", s.sid, s.name, s.lname, s.grade);
            printf("+-------+-----------------+-----------------+-------+\n");
            continue;
        }
        fprintf(temp, "%d %s %s %d\n", s.sid, s.name, s.lname, s.grade);
    }
    fclose(fp);
    fclose(temp);
    if(!found) {
        printf("\nRecord with student id '%d' not found.\n", removeId);
        remove("temp.txt");  
    } else {
        remove("record.txt");
        rename("temp.txt", "record.txt");
        printf("\nRecord deleted successfully.\n");
    }
    printf("Press any key to continue...");
}

