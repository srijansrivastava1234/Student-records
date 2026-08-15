#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void add_student(void) {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (!fp) {
        perror("Error opening file");
        return;
    }

    Student s;
    printf("\n--- Add New Student Record ---\n");
    printf("Enter Roll Number: ");
    if (scanf("%d", &s.roll_no) != 1) {
        printf("Invalid input for roll number!\n");
        clear_input_buffer();
        fclose(fp);
        return;
    }
    clear_input_buffer();

    printf("Enter Full Name: ");
    if (fgets(s.name, sizeof(s.name), stdin) != NULL) {
        s.name[strcspn(s.name, "\n")] = '\0';
    }

    printf("Enter Course: ");
    if (fgets(s.course, sizeof(s.course), stdin) != NULL) {
        s.course[strcspn(s.course, "\n")] = '\0';
    }

    printf("Enter GPA (0.00 - 4.00): ");
    if (scanf("%f", &s.gpa) != 1) {
        printf("Invalid GPA!\n");
        clear_input_buffer();
        fclose(fp);
        return;
    }
    clear_input_buffer();

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("[SUCCESS] Student record added successfully!\n");
}

void display_all_students(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("\nNo student records found. Add a record first.\n");
        return;
    }

    Student s;
    int count = 0;

    printf("\n=========================================================================\n");
    printf("%-10s | %-25s | %-20s | %-6s\n", "Roll No", "Full Name", "Course", "GPA");
    printf("-------------------------------------------------------------------------\n");

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("%-10d | %-25s | %-20s | %-6.2f\n", s.roll_no, s.name, s.course, s.gpa);
        count++;
    }

    printf("=========================================================================\n");
    printf("Total Records: %d\n\n", count);

    fclose(fp);
}

void search_student_by_roll(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("\nNo student records database found.\n");
        return;
    }

    int target_roll;
    printf("\nEnter Roll Number to search: ");
    if (scanf("%d", &target_roll) != 1) {
        printf("Invalid roll number!\n");
        clear_input_buffer();
        fclose(fp);
        return;
    }
    clear_input_buffer();

    Student s;
    int found = 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll_no == target_roll) {
            printf("\n[RECORD FOUND]\n");
            printf("Roll Number : %d\n", s.roll_no);
            printf("Full Name   : %s\n", s.name);
            printf("Course      : %s\n", s.course);
            printf("GPA         : %.2f\n\n", s.gpa);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("[NOT FOUND] No record matching Roll Number %d.\n", target_roll);
    }

    fclose(fp);
}

void modify_student(void) {
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (!fp) {
        printf("\nNo student records database found.\n");
        return;
    }

    int target_roll;
    printf("\nEnter Roll Number to modify: ");
    if (scanf("%d", &target_roll) != 1) {
        printf("Invalid roll number!\n");
        clear_input_buffer();
        fclose(fp);
        return;
    }
    clear_input_buffer();

    Student s;
    int found = 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll_no == target_roll) {
            found = 1;
            printf("\nCurrent Record: %s (%s, GPA: %.2f)\n", s.name, s.course, s.gpa);
            
            printf("Enter New Name (or press Enter to keep current): ");
            char buffer[MAX_NAME_LEN];
            if (fgets(buffer, sizeof(buffer), stdin) != NULL && buffer[0] != '\n') {
                buffer[strcspn(buffer, "\n")] = '\0';
                strncpy(s.name, buffer, sizeof(s.name));
            }

            printf("Enter New Course (or press Enter to keep current): ");
            if (fgets(buffer, sizeof(buffer), stdin) != NULL && buffer[0] != '\n') {
                buffer[strcspn(buffer, "\n")] = '\0';
                strncpy(s.course, buffer, sizeof(s.course));
            }

            printf("Enter New GPA (or -1 to keep current): ");
            float new_gpa;
            if (scanf("%f", &new_gpa) == 1 && new_gpa >= 0) {
                s.gpa = new_gpa;
            }
            clear_input_buffer();

            fseek(fp, -((long)sizeof(Student)), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);
            printf("[SUCCESS] Student record updated successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("[NOT FOUND] No record matching Roll Number %d.\n", target_roll);
    }

    fclose(fp);
}

void delete_student(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("\nNo student records database found.\n");
        return;
    }

    int target_roll;
    printf("\nEnter Roll Number to delete: ");
    if (scanf("%d", &target_roll) != 1) {
        printf("Invalid roll number!\n");
        clear_input_buffer();
        fclose(fp);
        return;
    }
    clear_input_buffer();

    FILE *temp_fp = fopen("temp.dat", "wb");
    if (!temp_fp) {
        perror("Error creating temporary file");
        fclose(fp);
        return;
    }

    Student s;
    int found = 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll_no == target_roll) {
            found = 1;
        } else {
            fwrite(&s, sizeof(Student), 1, temp_fp);
        }
    }

    fclose(fp);
    fclose(temp_fp);

    if (found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
        printf("[SUCCESS] Student record deleted successfully!\n");
    } else {
        remove("temp.dat");
        printf("[NOT FOUND] No record matching Roll Number %d.\n", target_roll);
    }
}
