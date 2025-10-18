#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for student record
struct Student {
    int rollNo;
    char name[50];
    int age;
    float marks;
};

// Function to add a student record
void addStudent() {
    struct Student s;
    FILE *fp = fopen("students.dat", "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &s.rollNo);
    printf("Enter Name: ");
    getchar(); // clear newline
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0'; // remove newline
    printf("Enter Age: ");
    scanf("%d", &s.age);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
    printf("\n✅ Student record added successfully!\n");
}

// Function to display all student records
void displayStudents() {
    struct Student s;
    FILE *fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    while (fread(&s, sizeof(s), 1, fp)) {
        printf("\nRoll No: %d", s.rollNo);
        printf("\nName   : %s", s.name);
        printf("\nAge    : %d", s.age);
        printf("\nMarks  : %.2f\n", s.marks);
        printf("--------------------------\n");
    }

    fclose(fp);
}

// Function to search for a student by roll number
void searchStudent() {
    struct Student s;
    int roll, found = 0;
    FILE *fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("Enter Roll Number to search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.rollNo == roll) {
            printf("\nRecord Found:\n");
            printf("Roll No: %d\nName: %s\nAge: %d\nMarks: %.2f\n",
                   s.rollNo, s.name, s.age, s.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n❌ No record found with Roll No %d.\n", roll);

    fclose(fp);
}

// Function to update a student record
void updateStudent() {
    struct Student s;
    int roll, found = 0;
    FILE *fp = fopen("students.dat", "rb+");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("Enter Roll Number to update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.rollNo == roll) {
            printf("\nEnter new details:\n");
            printf("Enter Name: ");
            getchar();
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = '\0';
            printf("Enter Age: ");
            scanf("%d", &s.age);
            printf("Enter Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            printf("\n✅ Record updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n❌ No record found with Roll No %d.\n", roll);

    fclose(fp);
}

// Function to delete a student record
void deleteStudent() {
    struct Student s;
    int roll, found = 0;
    FILE *fp = fopen("students.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("Enter Roll Number to delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.rollNo != roll)
            fwrite(&s, sizeof(s), 1, temp);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);
    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        printf("\n✅ Record deleted successfully!\n");
    else
        printf("\n❌ No record found with Roll No %d.\n", roll);
}

// Main function
int main() {
    int choice;

    while (1) {
        printf("\n========== Student Management System ==========\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Student\n");
        printf("4. Update Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6:
                printf("\nExiting program. Goodbye!\n");
                exit(0);
            default:
                printf("\n❌ Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
