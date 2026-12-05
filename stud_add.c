#include "student.h"
#include <stdlib.h>
#include <string.h>

void add_student(Student **head)
{
    Student *node, *cur, *tail = NULL;
    int roll = 1, status;

    node = (Student *)malloc(sizeof(Student));
    if (!node) {
        printf("Memory allocation failed. Record not added.\n");
        return;
    }

    while (find_by_roll(*head, roll))
        roll++;

    node->rollno = roll;
    node->next = NULL;

    do {
        status = read_line("Enter student name: ", node->name, sizeof(node->name));
        if (!status) {
            free(node);
            return;
        }
        if (node->name[0] == '\0')
            printf("Name cannot be empty. Try again.\n");
    } while (node->name[0] == '\0');

    for (;;) {
        status = read_float("Enter percentage (0-100): ", &node->percentage);
        if (status == 0) { free(node); return; }
        if (status == 1 && node->percentage >= 0.0f &&
            node->percentage <= 100.0f)
            break;
        printf("Invalid percentage. Enter a value from 0 to 100.\n");
    }

    if (*head == NULL) {
        *head = node;
    } else {
        cur = *head;
        while (cur) {
            tail = cur;
            cur = cur->next;
        }
        tail->next = node;
    }

    printf("Record added successfully. Assigned roll number: %d\n", roll);
}
