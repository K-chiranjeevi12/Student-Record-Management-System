#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>

typedef struct student {
    int rollno;
    char name[50];
    float percentage;
    struct student *next;
} Student;

void add_student(Student **head);
void delete_student(Student **head);
void show_students(const Student *head);
void modify_student(Student *head);
void sort_students(Student **head);
void reverse_students(Student **head);
void delete_all_students(Student **head);

int save_students(const Student *head);
void load_students(Student **head);

int read_line(const char *prompt, char *buffer, size_t size);
int read_int(const char *prompt, int *value);
int read_float(const char *prompt, float *value);
char read_choice(const char *prompt);
Student *find_by_roll(Student *head, int rollno);
void print_student(const Student *student);

#endif
