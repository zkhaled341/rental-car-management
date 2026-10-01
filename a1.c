/*
 * Name: Zain Khaled
 * Student ID: 1376195
 * Date: Friday October 2nd, 2026
 * Assignment: CIS*2520 F26 Assignment 1 - Rental Car Linked Lists
 *
 * a1.c: main() and the menu loop of the car rental program.
 */

#include "a1.h"

/*
 * A basic menu based structure has been provided.
 */

int main(void) {

    /* Our three linked lists */
    struct car *available_head = NULL;
    struct car *rented_head = NULL;
    struct car *repair_head = NULL;

    int choice = 0;

    /*
     * TODO: restore the three lists from AVAILABLE_FILE, RENTED_FILE and
     * REPAIR_FILE here, before the menu starts.
     */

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

        /*
         * You will need to add the code for each case:
         *  - Call the appropriate functions.
         *  - Check every input (plate, mileage, date) and print an error
         *    message when it is not valid.
         *  - Read the plate number into a buffer larger than 8 characters
         *    and limit the width, e.g.:  char buf[100]; scanf("%99s", buf);
         *    then check its length and characters yourself.
         *  - On quit (7): save the three lists to their files and free them.
         * File format: plate,mileage,return_date
         */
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

        case 5:
            /* TODO: rent the first available car */
            break;

        case 6:
            /* TODO: print all the lists */
            break;

        case 7:
            /* TODO: save the lists to the files and free the memory */
            break;

        default:
            /* TODO: print a message for an invalid choice */
            break;
        }

    } while (choice != 7);

    return 0;
}
