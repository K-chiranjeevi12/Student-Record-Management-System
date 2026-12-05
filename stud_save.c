#include "student.h"
#include <stdlib.h>
#include <string.h>

int save_students(const Student *head)
{
    FILE *fp = fopen("student.dat", "wb");
    if (!fp) {
        perror("Unable to open student.dat for saving");
        return 0;
    }

    while (head) {
        if (fwrite(&head->rollno, sizeof(head->rollno), 1, fp) != 1 ||
            fwrite(head->name, sizeof(head->name), 1, fp) != 1 ||
            fwrite(&head->percentage, sizeof(head->percentage), 1, fp) != 1) {
            printf("Error while writing student.dat.\n");
            fclose(fp);
            return 0;
        }
        head = head->next;
    }

    if (fclose(fp) != 0) {
        printf("Error closing student.dat.\n");
        return 0;
    }
    printf("Student records saved to student.dat.\n");
    return 1;
}

void load_students(Student **head)
{
    FILE *fp = fopen("student.dat", "rb");
    Student *node, *tail = NULL;
    int roll;
    char name[50];
    float percentage;

    if (!fp)
        return; /* First run: no saved file yet. */

    while (fread(&roll, sizeof(roll), 1, fp) == 1) {
        if (fread(name, sizeof(name), 1, fp) != 1 ||
            fread(&percentage, sizeof(percentage), 1, fp) != 1) {
            printf("Warning: incomplete/corrupt record in student.dat. Loading stopped.\n");
            break;
        }

        name[sizeof(name) - 1] = '\0';
        if (roll <= 0 || name[0] == '\0' ||
            percentage < 0.0f || percentage > 100.0f ||
            find_by_roll(*head, roll) != NULL) {
            printf("Warning: invalid record skipped while loading.\n");
            continue;
        }

        node = (Student *)malloc(sizeof(Student));
        if (!node) {
            printf("Memory allocation failed while loading records.\n");
            break;
        }

        node->rollno = roll;
        strcpy(node->name, name);
        node->percentage = percentage;
        node->next = NULL;

        if (!*head)
            *head = node;
        else
            tail->next = node;
        tail = node;
    }

    fclose(fp);
}
