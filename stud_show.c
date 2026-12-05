#include "student.h"

void print_student(const Student *student)
{
    printf("%-10d %-30s %8.2f\n",
           student->rollno, student->name, student->percentage);
}

void show_students(const Student *head)
{
    if (!head) {
        printf("No student records available.\n");
        return;
    }

    printf("\n---------------------------------------------------------------\n");
    printf("%-10s %-30s %8s\n", "Roll No.", "Name", "Percentage");
    printf("---------------------------------------------------------------\n");

    while (head) {
        print_student(head);
        head = head->next;
    }
    printf("---------------------------------------------------------------\n");
}
