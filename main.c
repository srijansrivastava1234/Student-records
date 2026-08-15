#include <stdio.h>
#include <stdlib.h>
#include "student.h"

int main(void) {
    int choice;

    while (1) {
        printf("\n=========================================\n");
        printf("  STUDENT RECORD MANAGEMENT SYSTEM (C)   \n");
        printf("=========================================\n");
        printf("1. Add New Student Record\n");
        printf("2. Display All Student Records\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Modify Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Exit Program\n");
        printf("-----------------------------------------\n");
        printf("Enter your choice (1-6): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid selection! Please enter a number between 1 and 6.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                display_all_students();
                break;
            case 3:
                search_student_by_roll();
                break;
            case 4:
                modify_student();
                break;
            case 5:
                delete_student();
                break;
            case 6:
                printf("\nExiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid selection! Please enter a number between 1 and 6.\n");
        }
    }

    return 0;
}
