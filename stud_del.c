#include "student.h"
#include <stdlib.h>
#include <string.h>

static void delete_by_roll(Student **head, int roll)
{
    Student *cur = *head, *prev = NULL;

    while (cur && cur->rollno != roll) {
        prev = cur;
        cur = cur->next;
    }

    if (!cur) {
        printf("No record found with roll number %d.\n", roll);
        return;
    }

    if (prev)
        prev->next = cur->next;
    else
        *head = cur->next;

    free(cur);
    printf("Record deleted successfully.\n");
}

void delete_student(Student **head)
{
    char choice, name[50];
    int roll, status, matches = 0;
    Student *cur;

    if (!*head) {
        printf("No records to delete.\n");
        return;
    }

    choice = read_choice("R/r: Delete by roll number\nN/n: Delete by name\nChoice: ");

    if (choice == 'r' || choice == 'R') {
        status = read_int("Enter roll number: ", &roll);
        if (status != 1 || roll <= 0) {
            printf("Invalid roll number.\n");
            return;
        }
        delete_by_roll(head, roll);
    } else if (choice == 'n' || choice == 'N') {
        if (!read_line("Enter name: ", name, sizeof(name)) || name[0] == '\0') {
            printf("Invalid name.\n");
            return;
        }

        for (cur = *head; cur; cur = cur->next) {
            if (strcmp(cur->name, name) == 0) {
                print_student(cur);
                matches++;
            }
        }

        if (!matches) {
            printf("No record found with that name.\n");
            return;
        }

        if (matches > 1)
            printf("Multiple matches found. Select the roll number to delete.\n");

        status = read_int("Enter roll number to delete: ", &roll);
        if (status != 1 || roll <= 0) {
            printf("Invalid roll number.\n");
            return;
        }

        cur = find_by_roll(*head, roll);
        if (!cur || strcmp(cur->name, name) != 0) {
            printf("The selected roll number does not match the entered name.\n");
            return;
        }
        delete_by_roll(head, roll);
    } else {
        printf("Invalid delete choice.\n");
    }
}
