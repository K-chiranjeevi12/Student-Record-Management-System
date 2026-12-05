#include "student.h"
#include <string.h>
#include <math.h>

static void update_record(Student *student)
{
    char name[50];
    float percentage;
    int status;

    printf("Current details:\n");
    printf("%-10s %-30s %8s\n", "Roll No.", "Name", "Percentage");
    print_student(student);

    do {
        if (!read_line("Enter updated name: ", name, sizeof(name)))
            return;
        if (name[0] == '\0')
            printf("Name cannot be empty.\n");
    } while (name[0] == '\0');

    for (;;) {
        status = read_float("Enter updated percentage (0-100): ", &percentage);
        if (status == 0) return;
        if (status == 1 && percentage >= 0.0f && percentage <= 100.0f)
            break;
        printf("Invalid percentage. Enter a value from 0 to 100.\n");
    }

    strcpy(student->name, name);
    student->percentage = percentage;
    printf("Record modified successfully.\n");
}

void modify_student(Student *head)
{
    char choice, name[50];
    int roll, status, matches = 0;
    float percentage;
    Student *cur, *selected = NULL;

    if (!head) {
        printf("No records to modify.\n");
        return;
    }

    choice = read_choice(
        "R/r: Search by roll number\nN/n: Search by name\nP/p: Search by percentage\nChoice: ");

    if (choice == 'r' || choice == 'R') {
        status = read_int("Enter roll number: ", &roll);
        if (status != 1 || roll <= 0) {
            printf("Invalid roll number.\n");
            return;
        }
        selected = find_by_roll(head, roll);
    } else if (choice == 'n' || choice == 'N') {
        if (!read_line("Enter name: ", name, sizeof(name)) || name[0] == '\0') {
            printf("Invalid name.\n");
            return;
        }
        for (cur = head; cur; cur = cur->next) {
            if (strcmp(cur->name, name) == 0) {
                print_student(cur);
                selected = cur;
                matches++;
            }
        }
        if (matches > 1) {
            status = read_int("Enter roll number of the record to modify: ", &roll);
            if (status != 1) { printf("Invalid roll number.\n"); return; }
            selected = find_by_roll(head, roll);
            if (!selected || strcmp(selected->name, name) != 0) selected = NULL;
        }
    } else if (choice == 'p' || choice == 'P') {
        status = read_float("Enter percentage to search: ", &percentage);
        if (status != 1 || percentage < 0.0f || percentage > 100.0f) {
            printf("Invalid percentage.\n");
            return;
        }
        for (cur = head; cur; cur = cur->next) {
            if (fabsf(cur->percentage - percentage) < 0.001f) {
                print_student(cur);
                selected = cur;
                matches++;
            }
        }
        if (matches > 1) {
            status = read_int("Enter roll number of the record to modify: ", &roll);
            if (status != 1) { printf("Invalid roll number.\n"); return; }
            selected = find_by_roll(head, roll);
            if (!selected || fabsf(selected->percentage - percentage) >= 0.001f)
                selected = NULL;
        }
    } else {
        printf("Invalid modification choice.\n");
        return;
    }

    if (!selected) {
        printf("No matching record found.\n");
        return;
    }
    update_record(selected);
}
