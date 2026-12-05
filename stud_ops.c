#include "student.h"
#include <stdlib.h>
#include <string.h>

Student *find_by_roll(Student *head, int rollno)
{
    while (head) {
        if (head->rollno == rollno)
            return head;
        head = head->next;
    }
    return NULL;
}

void delete_all_students(Student **head)
{
    Student *cur = *head, *next;

    while (cur) {
        next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
    printf("All records deleted from memory. student.dat was not changed.\n");
}

void reverse_students(Student **head)
{
    Student *prev = NULL, *cur = *head, *next;

    while (cur) {
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    *head = prev;
    printf("List reversed.\n");
}

static int comes_after(const Student *a, const Student *b, char mode)
{
    if (mode == 'n' || mode == 'N')
        return strcmp(a->name, b->name) > 0;
    return a->percentage < b->percentage; /* descending */
}

void sort_students(Student **head)
{
    char mode = read_choice("N/n: Sort by name\nP/p: Sort by percentage (descending)\nChoice: ");
    Student *sorted = NULL, *cur, *next, **place;

    if (mode != 'n' && mode != 'N' && mode != 'p' && mode != 'P') {
        printf("Invalid sort choice.\n");
        return;
    }
    if (!*head || !(*head)->next) {
        printf("List has fewer than two records; nothing to sort.\n");
        return;
    }

    /* Insertion sort by relinking the original nodes; no new nodes are allocated. */
    while (*head) {
        cur = *head;
        *head = (*head)->next;

        place = &sorted;
        while (*place && !comes_after(*place, cur, mode))
            place = &(*place)->next;

        next = *place;
        cur->next = next;
        *place = cur;
    }

    *head = sorted;
    printf("Records sorted successfully.\n");
}
