#include "student.h"
#include <stdlib.h>

int main(void)
{
    Student *head = NULL;
    char choice, exit_choice;

    load_students(&head);

    for (;;) {
        printf("\n      STUDENT RECORD MENU     \n");
        printf("a/A : Add new record\n");
        printf("d/D : Delete a record\n");
        printf("s/S : Show the list\n");
        printf("m/M : Modify a record\n");
        printf("v/V : Save records\n");
        printf("e/E : Exit\n");
        printf("t/T : Sort the list\n");
        printf("l/L : Delete all the records\n");
        printf("r/R : Reverse the list\n");

        choice = read_choice("Enter your choice: ");

        switch (choice) {
            case 'a': case 'A': add_student(&head); break;
            case 'd': case 'D': delete_student(&head); break;
            case 's': case 'S': show_students(head); break;
            case 'm': case 'M': modify_student(head); break;
            case 'v': case 'V': save_students(head); break;
            case 't': case 'T': sort_students(&head); break;
            case 'l': case 'L': delete_all_students(&head); break;
            case 'r': case 'R': reverse_students(&head); break;
            case 'e': case 'E':
                exit_choice = read_choice("S/s: Save and exit\nE/e: Exit without saving\nChoice: ");
                if (exit_choice == 's' || exit_choice == 'S') {
                    save_students(head);
                    while (head) {
                        Student *temp = head;
                        head = head->next;
                        free(temp);
                    }
                    printf("Exiting. Memory released.\n");
                    return 0;
                } else if (exit_choice == 'e' || exit_choice == 'E') {
                    while (head) {
                        Student *temp = head;
                        head = head->next;
                        free(temp);
                    }
                    printf("Exiting without saving. Memory released.\n");
                    return 0;
                } else {
                    printf("Invalid exit choice. Returning to menu.\n");
                }
                break;
            default:
                printf("Invalid menu choice. Please try again.\n");
        }
    }
}
