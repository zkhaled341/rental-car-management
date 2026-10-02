/*
 * Name: Zain Khaled
 * Student ID: 1376195
 * Date: Friday October 2nd, 2026
 * Assignment: CIS*2520 F26 Assignment 1 - Rental Car Linked Lists
 *
 * a1.c: main() and the menu loop of the car rental program.
 */

#include "a1.h"
#include <limits.h>
#include <errno.h>


//Check if the date is valid
static bool read_valid_date(const char *text, int *date_out) {
    int value;
    int month;
    int day;

    if (strlen(text) != 6) {
        printf("Invalid date: enter six digits yymmdd (month 01-12, day 01-31).\n");
        return false;
    }

    //Make sure every character is a digit
    for (int i = 0; i < 6; i++) {
        if (!isdigit((unsigned char)text[i])) {
            printf("Invalid date: enter six digits yymmdd (month 01-12, day 01-31).\n");
            return false;
        }
    }

    value = atoi(text);
    month = (value / 100) % 100;
    day = value % 100;

    //Check the month and day
    if (month < 1 || month > 12 || day < 1 || day > 31) {
        printf("Invalid date: enter six digits yymmdd (month 01-12, day 01-31).\n");
        return false;
    }

    *date_out = value;
    return true;
}


//Check if the plate is valid
static bool read_valid_plate(char *text) {
    int length = (int)strlen(text);

    if (length < 2 || length > MAX_PLATE_LEN) {
        printf("Invalid plate number: use 2 to 8 letters and digits only.\n");
        return false;
    }

    //Check each character and make letters uppercase
    for (int i = 0; i < length; i++) {
        if (!isalnum((unsigned char)text[i])) {
            printf("Invalid plate number: use 2 to 8 letters and digits only.\n");
            return false;
        }

        text[i] = (char)toupper((unsigned char)text[i]);
    }

    return true;
}


//Check if the mileage is valid
static bool read_valid_mileage(const char *text, int *mileage_out) {
    char *end;
    long value;

    if (text[0] == '\0') {
        printf("Invalid mileage: enter an integer of zero or larger.\n");
        return false;
    }

    //Check that every character is a digit
    for (int i = 0; text[i] != '\0'; i++) {
        if (!isdigit((unsigned char)text[i])) {
            printf("Invalid mileage: enter an integer of zero or larger.\n");
            return false;
        }
    }

    errno = 0;
    value = strtol(text, &end, 10);

    if (errno == ERANGE || *end != '\0' || value > INT_MAX) {
        printf("Invalid mileage: enter an integer of zero or larger.\n");
        return false;
    }

    *mileage_out = (int)value;
    return true;
}


//Find a car using its plate
static struct car *find_car(struct car *head, char plate[]) {
    struct car *cur = head;

    while (cur != NULL) {
        if (strlen(cur->plate) == strlen(plate)) {
            bool same = true;

            //Compare the plates
            for (int i = 0; plate[i] != '\0'; i++) {
                if (toupper((unsigned char)cur->plate[i]) !=
                    toupper((unsigned char)plate[i])) {
                    same = false;
                    break;
                }
            }

            if (same) {
                return cur;
            }
        }

        cur = cur->next;
    }

    return NULL;    //Plate was not found
}


int main(void) {

    struct car *available_head = NULL;
    struct car *rented_head = NULL;
    struct car *repair_head = NULL;

    int choice = 0;

    //Read the three lists from the files
    read_file_into_list(AVAILABLE_FILE, &available_head);
    read_file_into_list(RENTED_FILE, &rented_head);
    read_file_into_list(REPAIR_FILE, &repair_head);

    //Sort the lists after loading
    sort_list(&available_head, true, false);
    sort_list(&rented_head, false, true);

    do {
        prompt();

        //Read the menu choice
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                choice = 7;
            } else {
                choice = 0;

                //Clear the bad input
                while (getchar() != '\n' && !feof(stdin)) {
                }
            }
        }

        switch (choice) {

            //Add a new car
            case 1: {
                char plate_buf[100];
                char mileage_buf[100];
                int mileage;

                //Get the plate and mileage
                printf("Enter plate number (2-8 letters or digits): ");
                if (scanf("%99s", plate_buf) != 1) {
                    break;
                }

                printf("Enter mileage: ");
                if (scanf("%99s", mileage_buf) != 1) {
                    break;
                }

                //Check the plate first
                if (!read_valid_plate(plate_buf)) {
                    break;
                }

                //Check if the plate already exists
                if (is_plate_in_list(available_head, plate_buf) ||
                    is_plate_in_list(rented_head, plate_buf) ||
                    is_plate_in_list(repair_head, plate_buf)) {

                    printf("Error: plate %s is already in the system.\n",
                           plate_buf);
                    break;
                }

                if (!read_valid_mileage(mileage_buf, &mileage)) {
                    break;
                }

                //Add the new car
                insert_to_list(&available_head, plate_buf,
                               mileage, NO_RETURN_DATE);

                sort_list(&available_head, true, false);

                printf("Car %s (%d km) added to the available-for-rent list.\n",
                       plate_buf, mileage);

                break;
            }


            //Return a rented car to available
            case 2: {
                char plate_buf[100];
                char mileage_buf[100];
                int mileage;
                struct car *rented_car;
                struct car *removed_car;
                double charge;

                //Get the plate and mileage
                printf("Enter plate number (2-8 letters or digits): ");
                if (scanf("%99s", plate_buf) != 1) {
                    break;
                }

                printf("Enter mileage: ");
                if (scanf("%99s", mileage_buf) != 1) {
                    break;
                }

                //Check the plate first
                if (!read_valid_plate(plate_buf)) {
                    break;
                }

                rented_car = find_car(rented_head, plate_buf);

                if (rented_car == NULL) {
                    printf("Error: plate %s is not in the rented list.\n",
                           plate_buf);
                    break;
                }

                if (!read_valid_mileage(mileage_buf, &mileage)) {
                    break;
                }

                //Mileage has to be higher than before
                if (mileage <= rented_car->mileage) {
                    printf("Invalid mileage: must be an integer larger than "
                           "the previous mileage (%d).\n",
                           rented_car->mileage);
                    break;
                }

                //Calculate the charge
                charge = profit_calculator(rented_car->mileage, mileage);

                removed_car = remove_car_from_list(&rented_head, plate_buf);

                removed_car->mileage = mileage;
                removed_car->return_date = NO_RETURN_DATE;

                //Put the car into available
                insert_to_list(&available_head,
                               removed_car->plate,
                               removed_car->mileage,
                               removed_car->return_date);

                sort_list(&available_head, true, false);

                printf("Car %s moved from the rented list to the "
                       "available-for-rent list.\n",
                       removed_car->plate);
                printf("Charge: $%.2f\n", charge);

                free(removed_car);    //Free the old node

                break;
            }


            //Return a rented car to repair
            case 3: {
                char plate_buf[100];
                char mileage_buf[100];
                int mileage;
                struct car *rented_car;
                struct car *removed_car;
                double charge;

                //Get the plate and mileage
                printf("Enter plate number (2-8 letters or digits): ");
                if (scanf("%99s", plate_buf) != 1) {
                    break;
                }

                printf("Enter mileage: ");
                if (scanf("%99s", mileage_buf) != 1) {
                    break;
                }

                //Check the plate first
                if (!read_valid_plate(plate_buf)) {
                    break;
                }

                rented_car = find_car(rented_head, plate_buf);

                if (rented_car == NULL) {
                    printf("Error: plate %s is not in the rented list.\n",
                           plate_buf);
                    break;
                }

                if (!read_valid_mileage(mileage_buf, &mileage)) {
                    break;
                }

                //Mileage has to be higher than before
                if (mileage <= rented_car->mileage) {
                    printf("Invalid mileage: must be an integer larger than "
                           "the previous mileage (%d).\n",
                           rented_car->mileage);
                    break;
                }

                //Calculate the charge
                charge = profit_calculator(rented_car->mileage, mileage);

                removed_car = remove_car_from_list(&rented_head, plate_buf);

                removed_car->mileage = mileage;
                removed_car->return_date = NO_RETURN_DATE;

                //Put the car into repair
                insert_to_list(&repair_head,
                               removed_car->plate,
                               removed_car->mileage,
                               removed_car->return_date);

                printf("Car %s moved from the rented list to the repair list.\n",
                       removed_car->plate);
                printf("Charge: $%.2f\n", charge);

                free(removed_car);

                break;
            }


            //Move a repaired car to available
            case 4: {
                char plate_buf[100];
                struct car *repair_car;
                struct car *removed_car;

                printf("Enter plate number (2-8 letters or digits): ");
                if (scanf("%99s", plate_buf) != 1) {
                    break;
                }

                //Check the plate
                if (!read_valid_plate(plate_buf)) {
                    break;
                }

                repair_car = find_car(repair_head, plate_buf);

                if (repair_car == NULL) {
                    printf("Error: plate %s is not in the repair list.\n",
                           plate_buf);
                    break;
                }

                removed_car = remove_car_from_list(&repair_head, plate_buf);

                removed_car->return_date = NO_RETURN_DATE;

                //Put the car back into available
                insert_to_list(&available_head,
                               removed_car->plate,
                               removed_car->mileage,
                               removed_car->return_date);

                sort_list(&available_head, true, false);

                printf("Car %s moved from the repair list to the "
                       "available-for-rent list.\n",
                       removed_car->plate);

                free(removed_car);

                break;
            }


            //Rent the first available car
            case 5: {
                char date_buf[100];
                int return_date;
                struct car *rented_car;

                //Check if there are any cars
                if (available_head == NULL) {
                    printf("No car is available for rent.\n");
                    break;
                }

                printf("Enter expected return date (yymmdd): ");
                if (scanf("%99s", date_buf) != 1) {
                    break;
                }

                //Check the date
                if (!read_valid_date(date_buf, &return_date)) {
                    break;
                }

                //Take the first available car
                rented_car = remove_first_from_list(&available_head);

                //Add it to rented
                insert_to_list(&rented_head,
                               rented_car->plate,
                               rented_car->mileage,
                               return_date);

                sort_list(&rented_head, false, true);

                printf("Car %s moved from the available-for-rent list "
                       "to the rented list. Expected return date: ",
                       rented_car->plate);

                date(return_date);
                printf("\n");

                free(rented_car);

                break;
            }


            //Print all three lists
            case 6:
                printf("\nAvailable-for-rent list:\n");
                print_list(available_head);

                printf("\nRented list:\n");
                print_list(rented_head);

                printf("\nIn-repair list:\n");
                print_list(repair_head);

                printf("\n");

                break;


            //Save the lists and quit
            case 7:
                write_list_to_file(AVAILABLE_FILE, available_head);
                write_list_to_file(RENTED_FILE, rented_head);
                write_list_to_file(REPAIR_FILE, repair_head);

                //Free all the nodes
                free_list(&available_head);
                free_list(&rented_head);
                free_list(&repair_head);

                printf("Lists saved to available.txt, rented.txt and "
                       "repair.txt. Goodbye!\n");

                break;


            //Invalid menu choice
            default:
                printf("Invalid choice: enter a number from 1 to 7.\n");
                break;
        }

    } while (choice != 7);

    return 0;
}