/*
 * Name: Zain Khaled
 * Student ID: 1376195
 * Date: Friday October 2nd, 2026
 * Assignment: CIS*2520 F26 Assignment 1 - Rental Car Linked Lists
 *
 * a1_functions.c: the linked list functions used by main() in a1.c.
 * Do NOT change the names, parameters or return types of the functions below.
 * You may add helper functions. A helper called by any function in this file
 * must be defined (and declared, if needed) in this file, not in a1.c or a1.h.
 * Note: strcasecmp() is not part of C99. To compare plates without regard to
 * case, compare them character by character with toupper() (from ctype.h).
 */

#include "a1.h"


/* Displays the primary user interface. This is already done for you. */
void prompt(void) {

  printf("1. Add a new car to the available-for-rent list,\n");
  printf("2. Add a returned car to the available-for-rent list,\n");
  printf("3. Add a returned car to the repair list,\n");
  printf("4. Transfer a car from the repair list to the available-for-rent list,\n");
  printf("5. Rent the first available car,\n");
  printf("6. Print all the lists,\n");
  printf("7. Quit.\n");
  printf("Enter your choice: ");
}

/**
 * Adds a new car at the END of the list. It does not sort the list and does
 * not check for duplicate plates (the caller does that).
 * @param head Pointer to the head of the list (*head is NULL for an empty list).
 * @param plate Character array containing the car's plate number (copied into the new node).
 * @param mileage Integer representing the car's mileage.
 * @param return_date Integer in yymmdd format, or NO_RETURN_DATE (-1) if the car has none.
 * @return Pointer to the newly added car, or NULL if memory could not be allocated.
 */
struct car * insert_to_list(struct car ** head, char plate[], int mileage, int return_date) {
    struct car *new_car = malloc(sizeof(struct car));   // 1. make a node
    if (new_car == NULL) {
        return NULL;
    }

    strncpy(new_car->plate, plate, MAX_PLATE_LEN);       // 2. fill it in
    new_car->plate[MAX_PLATE_LEN] = '\0';
    new_car->mileage = mileage;
    new_car->return_date = return_date;
    new_car->next = NULL;                                // it will be the last node

    if (*head == NULL) {                                 // 3a. empty list: it becomes the head
        *head = new_car;
    } else {                                             // 3b. otherwise walk to the last node
        struct car *cur = *head;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = new_car;                             // and link it on
    }
    return new_car;
}

/**
 * Prints all the cars in the list, one car per line, in this format:
 *     Plate: ABC123, Mileage: 10000
 *     Plate: JKL890, Mileage: 98000, Return date: 26/10/05
 * The return date (printed with date()) is shown only if the car has one.
 * An empty list prints the single line:  (empty)
 * @param head Pointer to the head of the list.
 */
void print_list(struct car *head) {
    if (head == NULL) {
        printf("(empty)\n");   // print the "(empty)" line
        return;
    }
    struct car *cur = head;
    while (cur != NULL) {
    printf("Plate: %s, Mileage: %d", cur->plate, cur->mileage);

        if (cur->return_date != NO_RETURN_DATE) {
            printf(", Return date: ");
            date(cur->return_date); //Return date function prints
        }


        printf("\n");   //Add a line for every car
        cur = cur->next;
    }
}


//Returns true if two plates are equal, ignoring upper/lower case
static bool same_plate(const char *a, const char *b) {
    int i = 0;

    //Walk both strings while neither has ended
    while (a[i] != '\0' && b[i] != '\0') {
        if (toupper((unsigned char)a[i]) != toupper((unsigned char)b[i])) {
            return false;               //Found a different letter
        }
        i++;
    }

    //At least one string ended: equal only if BOTH ended
    return a[i] == b[i];
}

/**
 * Checks if a plate is already in the list. The comparison ignores case:
 * "abc123" and "ABC123" are the same plate.
 * @param head Pointer to the head of the list.
 * @param plate Character array containing the plate number to look for.
 * @return true if the plate is found, false otherwise (including an empty list).
 */
bool is_plate_in_list(struct car * head, char plate[]) {
    struct car *cur = head;

    while (cur != NULL) {
        if (same_plate(cur->plate, plate)) {    /* this car's plate, and the one we're looking for */
            return true;
        }
        cur = cur->next;
    }

    return false;      /* walked the whole list, never found it */
}

/**
 * Swaps the data of two cars in the list.
 * @param a Pointer to the first car.
 * @param b Pointer to the second car.
 * Swaps the plate, mileage and return date of the two cars. The next
 * pointers are not changed.
 */
void swap(struct car *a, struct car *b) {
    char temp_plate[MAX_PLATE_LEN + 1];     //Room for 8 characters plus '\0'
    int temp_mileage;
    int temp_date;

    //Swap the plates
    strcpy(temp_plate, a->plate);
    strcpy(a->plate, b->plate);
    strcpy(b->plate, temp_plate);

    //Swap the mileages
    temp_mileage = a->mileage;
    a->mileage = b->mileage;
    b->mileage = temp_mileage;

    //Swap the return dates
    temp_date = a->return_date;
    a->return_date = b->return_date;
    b->return_date = temp_date;
}


/**
 * Sorts the list in ascending order.
 * @param head Pointer to the head of the list.
 * @param sort_by_mileage If true, sort by mileage (least miles first).
 * @param sort_by_return_date If true (and sort_by_mileage is false), sort by
 *        return date (earliest first).
 * If both are false the list is not changed. Cars with an equal key keep
 * their current order. An empty list or a list with one car is fine.
 */
void sort_list(struct car ** head, bool sort_by_mileage, bool sort_by_return_date) {
    //Nothing to do for an empty list or when no sort key is chosen
    if (*head == NULL || (!sort_by_mileage && !sort_by_return_date)) {
        return;
    }

    bool swapped;
    do {
        swapped = false;                    //Assume this pass finds nothing out of order
        struct car *cur = *head;            //Start each pass at the first car

        while (cur->next != NULL) {
            bool out_of_order;

            if (sort_by_mileage) {
                out_of_order = cur->mileage > cur->next->mileage;
            } else {
                out_of_order = cur->return_date > cur->next->return_date;
            }

            if (out_of_order) {
                swap(cur, cur->next);
                swapped = true;
            }
            cur = cur->next;
        }
    } while (swapped);
}

/**
 * Removes a car from the list by its plate number (case is ignored).
 * The car is unlinked from the list but NOT freed: the caller becomes the
 * owner of the returned node and must free it when done.
 * @param head Pointer to the head of the list.
 * @param plate Character array containing the plate number.
 * @return Pointer to the removed car, or NULL if the plate is not in the list.
 */
struct car * remove_car_from_list(struct car **head, char plate[]) {
    struct car *prev = NULL;
    struct car *cur = *head;

    while (cur != NULL) {
        if (same_plate(cur->plate, plate)) {
            if (prev == NULL) {
                *head = cur->next;          //Case 1: removing the first car
            } else {
                prev->next = cur->next;     //Case 2: skip over cur
            }
            cur->next = NULL;               //Detach the removed car
            return cur;
        }
        prev = cur;                         //Prev trails one step behind cur
        cur = cur->next;
    }

    return NULL;                            //Plate not found
}

/**
 * Removes the first car from the list. The car is unlinked but NOT freed:
 * the caller must free it.
 * @param head Pointer to the head of the list.
 * @return Pointer to the removed car, or NULL if the list is empty.
 */
struct car * remove_first_from_list(struct car **head) {
    if (*head == NULL) {
        return NULL;
    }

    struct car *first = *head;    // save it before moving head
    *head = (*head)->next;        // head now points at the 2nd node
    first->next = NULL;           // detach the removed node
    return first;
}


/**
 * Calculates the rental charge for a returned car.
 * The distance driven is final_mileage - initial_mileage (in km).
 * The charge is $80.00 for up to 200 km, plus $0.15 for each km beyond 200.
 * (The function name says "profit"; it returns the charge for the customer.)
 * @param initial_mileage Integer representing the car's mileage before the rental.
 * @param final_mileage Integer representing the car's mileage when it is returned.
 * @return Double value representing the charge in dollars.
 */
double profit_calculator(int initial_mileage, int final_mileage) {
    int driven_mileage = final_mileage - initial_mileage;
    double charge;

    if (driven_mileage <= 200) {
        charge = 80;        //Flat rate
    }else{
        charge = 80+((driven_mileage-200)*0.15);        //Flat rate + extra mileage multiplier
    }

    return charge;
}

/**
 * Writes the list of cars to a text file, one car per line, in the format:
 *     plate,mileage,return_date
 * The return date is written as six digits (e.g. 050101) or as -1 if the car
 * has none. An existing file is overwritten. An empty list gives an empty file.
 * @param filename Character array with the file name.
 * @param head Pointer to the head of the list.
 */
void write_list_to_file(char *filename, struct car *head) {
    FILE *fp = fopen(filename, "w");        //"w" creates the file
    if (fp == NULL) {
        return;                             //Could not open the file
    }

    struct car *cur = head;
    while (cur != NULL) {
        if (cur->return_date == NO_RETURN_DATE) {
            fprintf(fp, "%s,%d,-1\n", cur->plate, cur->mileage);
        } else {
            //%06d keeps the leading zero
            fprintf(fp, "%s,%d,%06d\n", cur->plate, cur->mileage, cur->return_date);
        }
        cur = cur->next;
    }

    fclose(fp);                             //Close the file when finished;
}

/**
 * Reads cars from a text file (format: plate,mileage,return_date) and adds
 * each one at the END of the list, in the order they appear in the file (no
 * sorting). If the file cannot be opened the list is left unchanged.
 * @param filename Character array with the file name.
 * @param head Pointer to the head of the list.
 */
void read_file_into_list(char *filename, struct car **head) {
    FILE *fp = fopen(filename, "r");        //Read-only
    if (fp == NULL) {
        return;                             //No file yet
    }

    char plate[MAX_PLATE_LEN + 1];
    int mileage;
    int return_date;

    //Each line looks like ABC123,10000,-1; fscanf returns 3 when all fields were read
    while (fscanf(fp, " %8[^,],%d,%d", plate, &mileage, &return_date) == 3) {
        insert_to_list(head, plate, mileage, return_date);
    }

    fclose(fp);
}

/**
 * Prints a date in the format yy/mm/dd, without a newline. For example,
 * 261005 prints 26/10/05 and 050101 prints 05/01/01.
 * @param yymmdd Integer representing the date in yymmdd format.
 */
void date(int yymmdd) {
    int year = yymmdd/10000;
    int month = (yymmdd/100) % 100;
    int day = yymmdd % 100;
printf("%02d/%02d/%02d", year, month, day);
}

/**
 * Frees all the memory allocated for the cars in the list and sets *head
 * to NULL.
 * @param head Pointer to the head of the list.
 */
void free_list(struct car ** head) {
    struct car *cur = *head;    //Start at first node
    struct car *next;           //To hold the node

    while (cur != NULL) {
        next = cur->next;       //Save the node
        free(cur);              //Free cur
        cur = next;             //Move to next
    }

    *head = NULL;       //List is now empty

}
