/*
 * Name: Zain Khaled
 * Student ID: 1376195
 * Date: Friday October 2nd, 2026
 * Assignment: CIS*2520 F26 Assignment 1 - Rental Car Linked Lists
 *
 * a1.c: main() and the menu loop of the car rental program.
 */

#include "a1.h"

//Checks a return date typed as text; prints a message and returns false if it is bad
static bool read_valid_date(const char *text, int *date_out) {
    //The date must be exactly six characters, all digits
    if (strlen(text) != 6) {
        printf("Invalid return date: it must be exactly six digits (yymmdd).\n");
        return false;
    }
    for (int i = 0; i < 6; i++) {
        if (!isdigit((unsigned char)text[i])) {
            printf("Invalid return date: it must be exactly six digits (yymmdd).\n");
            return false;
        }
    }

    int value = atoi(text);
    int month = (value / 100) % 100;
    int day = value % 100;

    if (month > 12 || month < 1) {                       //Month must be 1 to 12
        printf("Invalid return date: the month must be 1 to 12.\n");
        return false;
    }
    if (day > 31 || day < 1) {                       //Day must be 1 to 31
        printf("Invalid return date: the day must be 1 to 31.\n");
        return false;
    }

    *date_out = value;                  //Hand the checked date back to the caller
    return true;
}

int main(void) {

    //Our three linked lists
    struct car *available_head = NULL;
    struct car *rented_head = NULL;
    struct car *repair_head = NULL;

    int choice = 0;

    //Restore the three lists from their files
    read_file_into_list(AVAILABLE_FILE, &available_head);
    read_file_into_list(RENTED_FILE, &rented_head);
    read_file_into_list(REPAIR_FILE, &repair_head);

    //Put the two ordered lists in order
    sort_list(&available_head, true, false);
    sort_list(&rented_head, false, true);

    do {
        prompt();

        /*
         * Read the menu choice. If the input is not a number, discard the
         * rest of the line so the loop does not repeat forever. End of
         * input (EOF) is treated as quit.
         */
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                choice = 7;
            } else {
                choice = 0;
                while (getchar() != '\n' && !feof(stdin)) {
                }
            }
        }

        switch (choice) {
        case 1:
            /* TODO: add a new car to the available-for-rent list */
            break;

        case 2:
            /* TODO: returned car -> available-for-rent list, print the charge */
            break;

        case 3:
            /* TODO: returned car -> repair list, print the charge */
            break;

        case 4:
            /* TODO: repair list -> available-for-rent list */
            break;

            case 5: {
                //Nothing to rent: say so without asking for a date
                if (available_head == NULL) {
                    printf("No cars are available to rent.\n");
                    break;
                }

                char date_buf[100];
                int return_date;

                printf("Enter expected return date (yymmdd): ");
                if (scanf("%99s", date_buf) != 1) {
                    break;
                }

                //Check the date BEFORE touching any list
                if (!read_valid_date(date_buf, &return_date)) {
                    break;
                }

                //Move the first available car to the rented list, then keep that list in date order
                struct car *rented_car = remove_first_from_list(&available_head);
                insert_to_list(&rented_head, rented_car->plate, rented_car->mileage, return_date);
                sort_list(&rented_head, false, true);

                printf("Car %s moved from the available-for-rent list to the rented list. Expected return date: ",
                       rented_car->plate);
                date(return_date);
                printf("\n");

                free(rented_car);       //insert_to_list made its own copy, so free the old node
                break;
            }

        case 6:
            printf("\nAvailable-for-rent list:\n");
            print_list(available_head);
            printf("\nRented list:\n");
            print_list(rented_head);
            printf("\nIn-repair list:\n");
            print_list(repair_head);
            printf("\n");
            break;

        case 7:
            //Save all three lists, then free them
            write_list_to_file(AVAILABLE_FILE, available_head);
            write_list_to_file(RENTED_FILE, rented_head);
            write_list_to_file(REPAIR_FILE, repair_head);
            free_list(&available_head);
            free_list(&rented_head);
            free_list(&repair_head);
            printf("Lists saved to available.txt, rented.txt and repair.txt. Goodbye!\n");
            break;

        default:
            printf("Invalid choice. Please enter a number from 1 to 7.\n");
            break;
        }

    } while (choice != 7);

    return 0;
}