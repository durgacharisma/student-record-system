#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int id;
    char name[50];
    int age;
    char course[50];
};

void addStudent();
void viewStudents();
void searchStudent();
void deleteStudent();
void updateStudent();

int main()
{
    int choice;

    while(1)
    {
        printf("\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }
}

void addStudent()
{
    FILE *fp = fopen("students.txt", "a");
    struct Student s;

    printf("Enter ID: ");
    scanf("%d", &s.id);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Age: ");
    scanf("%d", &s.age);

    printf("Enter Course: ");
    scanf(" %[^\n]", s.course);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Student Added Successfully!\n");
}

void viewStudents()
{
    FILE *fp = fopen("students.txt", "r");
    struct Student s;

    if(fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    while(fread(&s, sizeof(s), 1, fp))
    {
        printf("\nID: %d", s.id);
        printf("\nName: %s", s.name);
        printf("\nAge: %d", s.age);
        printf("\nCourse: %s\n", s.course);
    }

    fclose(fp);
}

void searchStudent()
{
    FILE *fp = fopen("students.txt", "r");
    struct Student s;
    int id, found = 0;

    printf("Enter ID to search: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.id == id)
        {
            printf("\nStudent Found:\n");
            printf("ID: %d\nName: %s\nAge: %d\nCourse: %s\n",
                   s.id, s.name, s.age, s.course);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Student not found!\n");

    fclose(fp);
}

void deleteStudent()
{
    FILE *fp = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Student s;
    int id, found = 0;

    printf("Enter ID to delete: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.id != id)
            fwrite(&s, sizeof(s), 1, temp);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found)
        printf("Student Deleted Successfully!\n");
    else
        printf("Student Not Found!\n");
}

void updateStudent()
{
    FILE *fp = fopen("students.txt", "r+");
    struct Student s;
    int id, found = 0;

    printf("Enter ID to update: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.id == id)
        {
            printf("Enter New Name: ");
            scanf(" %[^\n]", s.name);

            printf("Enter New Age: ");
            scanf("%d", &s.age);

            printf("Enter New Course: ");
            scanf(" %[^\n]", s.course);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            found = 1;
            break;
        }
    }

    if(found)
        printf("Student Updated Successfully!\n");
    else
        printf("Student Not Found!\n");

    fclose(fp);
}
