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

//Checks a plate typed by the user and converts it to upper case; prints a message if it is bad
static bool read_valid_plate(char *text) {
    int length = strlen(text);

    if (length < 2 || length > MAX_PLATE_LEN) {
        printf("Invalid plate number: the length must be 2 to 8 characters.\n");
        return false;
    }
    for (int i = 0; i < length; i++) {
        if (!isalnum((unsigned char)text[i])) {
            printf("Invalid plate number: only letters and digits are allowed.\n");
            return false;
        }
        text[i] = toupper((unsigned char)text[i]);      //Plates are stored in upper case
    }
    return true;
}

//Checks a mileage typed by the user: digits only, zero or larger, and small enough for an int
static bool read_valid_mileage(const char *text, int *mileage_out) {
    int length = strlen(text);

    for (int i = 0; i < length; i++) {
        if (!isdigit((unsigned char)text[i])) {
            printf("Invalid mileage: it must be a whole number, zero or larger.\n");
            return false;
        }
    }
    long value = strtol(text, NULL, 10);
    if (length > 10 || value > 2147483647L) {
        printf("Invalid mileage: the number is too large.\n");
        return false;
    }

    *mileage_out = (int)value;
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
            case 1: {
                char plate_buf[100];
                char mileage_buf[100];
                int mileage;

                //Read both inputs before checking either one
                printf("Enter plate number (2-8 letters or digits): ");
                if (scanf("%99s", plate_buf) != 1) {
                    break;
                }
                printf("Enter mileage: ");
                if (scanf("%99s", mileage_buf) != 1) {
                    break;
                }

                if (!read_valid_plate(plate_buf) || !read_valid_mileage(mileage_buf, &mileage)) {
                    break;
                }

                //A new car's plate must not be in ANY of the three lists
                if (is_plate_in_list(available_head, plate_buf) ||
                    is_plate_in_list(rented_head, plate_buf) ||
                    is_plate_in_list(repair_head, plate_buf)) {
                    printf("Error: plate %s is already in the system.\n", plate_buf);
                    break;
                    }

                insert_to_list(&available_head, plate_buf, mileage, NO_RETURN_DATE);
                sort_list(&available_head, true, false);        //Keep the list ordered by mileage
                printf("Car %s (%d km) added to the available-for-rent list.\n", plate_buf, mileage);
                break;
            }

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