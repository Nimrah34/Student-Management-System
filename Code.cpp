#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char studentID[20];
    char classID[10];
    char name[50];
    char email[50];
    char phone[20];
    float marks;
    char grade[10];
};

const char *FILE_NAME = "students.dat";

void calculateGrade(struct Student *s);
void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main(void) {
    int choice;

    while (1) {
        printf("\n====================================");
        printf("\n     STUDENT MANAGEMENT SYSTEM");
        printf("\n====================================");
        printf("\n1. Add Student Record");
        printf("\n2. View All Student Records");
        printf("\n3. Search Student Record");
        printf("\n4. Update Student Record");
        printf("\n5. Delete Student Record");
        printf("\n6. Exit");
        printf("\n====================================");
        printf("\nEnter your choice (1-6): ");

        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                printf("\nGoodbye!\n");
                exit(0);
            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}

void calculateGrade(struct Student *s) {
    if (s->marks >= 85)
        strcpy(s->grade, "A");
    else if (s->marks >= 70)
        strcpy(s->grade, "B");
    else if (s->marks >= 50)
        strcpy(s->grade, "C");
    else
        strcpy(s->grade, "Fail");
}

void addStudent() {
    FILE *fp = fopen(FILE_NAME, "ab");

    if (fp == NULL) {
        printf("\nError opening file!\n");
        return;
    }

    struct Student s, temp;

    printf("\nEnter Student ID: ");
    fgets(s.studentID, sizeof(s.studentID), stdin);
    s.studentID[strcspn(s.studentID, "\n")] = 0;

    FILE *check = fopen(FILE_NAME, "rb");

    if (check != NULL) {
        while (fread(&temp, sizeof(struct Student), 1, check) == 1) {
            if (strcmp(temp.studentID, s.studentID) == 0) {
                printf("\nStudent ID already exists!\n");
                fclose(check);
                fclose(fp);
                return;
            }
        }
        fclose(check);
    }

    printf("Enter Class ID: ");
    fgets(s.classID, sizeof(s.classID), stdin);
    s.classID[strcspn(s.classID, "\n")] = 0;

    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    printf("Enter Email: ");
    fgets(s.email, sizeof(s.email), stdin);
    s.email[strcspn(s.email, "\n")] = 0;

    printf("Enter Phone Number: ");
    fgets(s.phone, sizeof(s.phone), stdin);
    s.phone[strcspn(s.phone, "\n")] = 0;

    do {
        printf("Enter Marks (0-100): ");
        scanf("%f", &s.marks);
        getchar();

        if (s.marks < 0 || s.marks > 100)
            printf("Invalid marks! Enter between 0 and 100.\n");

    } while (s.marks < 0 || s.marks > 100);

    calculateGrade(&s);

    fwrite(&s, sizeof(struct Student), 1, fp);

    fclose(fp);

    printf("\nStudent Record Added Successfully!\n");
}

void viewStudents() {
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("\nNo Records Found!\n");
        return;
    }

    struct Student s;

    printf("\n-----------------------------------------------------------------------------------------------------\n");
    printf("%-15s %-12s %-20s %-25s %-15s %-8s %-6s\n",
           "ID", "Class", "Name", "Email", "Phone", "Marks", "Grade");
    printf("-----------------------------------------------------------------------------------------------------\n");

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        printf("%-15s %-12s %-20s %-25s %-15s %-8.2f %-6s\n",
               s.studentID,
               s.classID,
               s.name,
               s.email,
               s.phone,
               s.marks,
               s.grade);
    }

    fclose(fp);
}

void searchStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("\nNo Records Found!\n");
        return;
    }

    char searchID[20];
    struct Student s;
    int found = 0;

    printf("\nEnter Student ID to Search: ");
    fgets(searchID, sizeof(searchID), stdin);
    searchID[strcspn(searchID, "\n")] = 0;

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (strcmp(searchID, s.studentID) == 0) {
            printf("\nRecord Found\n");
            printf("ID: %s\n", s.studentID);
            printf("Class: %s\n", s.classID);
            printf("Name: %s\n", s.name);
            printf("Email: %s\n", s.email);
            printf("Phone: %s\n", s.phone);
            printf("Marks: %.2f\n", s.marks);
            printf("Grade: %s\n", s.grade);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nRecord Not Found!\n");

    fclose(fp);
}

void updateStudent() {
    FILE *fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL) {
        printf("\nNo Records Found!\n");
        return;
    }

    char searchID[20];
    struct Student s;
    int found = 0;

    printf("\nEnter Student ID to Update: ");
    fgets(searchID, sizeof(searchID), stdin);
    searchID[strcspn(searchID, "\n")] = 0;

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {

        if (strcmp(searchID, s.studentID) == 0) {

            found = 1;

            printf("\n--- Current Data --- \n");
            printf("Class ID: %s | Name: %s | Email: %s | Phone: %s | Marks: %.2f\n", 
                   s.classID, s.name, s.email, s.phone, s.marks);

            printf("\nEnter New Class ID: ");
            fgets(s.classID, sizeof(s.classID), stdin);
            s.classID[strcspn(s.classID, "\n")] = 0;

            printf("Enter New Name: ");
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;

            printf("Enter New Email: ");
            fgets(s.email, sizeof(s.email), stdin);
            s.email[strcspn(s.email, "\n")] = 0;

            printf("Enter New Phone Number: ");
            fgets(s.phone, sizeof(s.phone), stdin);
            s.phone[strcspn(s.phone, "\n")] = 0;

            do {
                printf("Enter New Marks (0-100): ");
                scanf("%f", &s.marks);
                getchar();

                if (s.marks < 0 || s.marks > 100)
                    printf("Invalid marks! Enter between 0 and 100.\n");

            } while (s.marks < 0 || s.marks > 100);

            calculateGrade(&s); 

            fseek(fp, -(long)sizeof(struct Student), SEEK_CUR);

            fwrite(&s, sizeof(struct Student), 1, fp);

            printf("\nRecord Updated Successfully!\n");

            break;
        }
    }

    if (!found)
        printf("\nRecord Not Found!\n");

    fclose(fp);
}

void deleteStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("\nError Opening File!\n");

        if (fp)
            fclose(fp);

        if (temp)
            fclose(temp);

        return;
    }

    char searchID[20];
    struct Student s;
    int found = 0;

    printf("\nEnter Student ID to Delete: ");
    fgets(searchID, sizeof(searchID), stdin);
    searchID[strcspn(searchID, "\n")] = 0;

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {

        if (strcmp(searchID, s.studentID) != 0)
            fwrite(&s, sizeof(struct Student), 1, temp);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found)
        printf("\nRecord Deleted Successfully!\n");
    else
        printf("\nRecord Not Found!\n");
}
