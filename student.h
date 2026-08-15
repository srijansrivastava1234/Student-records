#ifndef STUDENT_H
#define STUDENT_H

#define MAX_NAME_LEN 50
#define MAX_COURSE_LEN 30
#define FILE_NAME "students.dat"

typedef struct {
    int roll_no;
    char name[MAX_NAME_LEN];
    float gpa;
    char course[MAX_COURSE_LEN];
} Student;

// Function declarations
void add_student(void);
void display_all_students(void);
void search_student_by_roll(void);
void modify_student(void);
void delete_student(void);
void clear_input_buffer(void);

#endif // STUDENT_H
