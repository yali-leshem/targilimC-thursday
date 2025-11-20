/*------------------------------------------------------
* Filename: sort_YaliLeshem.c
* Description: bubble sort implementations for strings using two different comparisons - lengths and alphabetical orders
* Author: Yali Leshem
-------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h> 
#include <dynamic_scanf_YaliLeshem.c>

#define NUM_STRINGS 5
#define FAILURE -2
#define NEG_VALUE -1
#define EQUAL 0
#define POS_VALUE 1

void swap(void **first, void **second) {
    if (!first || !second) { // recieves addresses of char* pointers in memory to swap their contents
        return; 
    }
    void *temp = *first;
    *first = *second;
    *second = temp;
}

/*------------------------------------------------------
* Function Name - compare_len
*
* Function Purpose - find out whether first string or second string is longer
*
* Parameters – char *first, *second - two strings to be compared
*
* Return value - -2 in case of a failure, -1 in case second is longer than first,
* 0 in case their lengths are equal and 1 if first's length is longer than second's
*
-------------------------------------------------------*/
int compare_len (char *first, char *second) {
    if (!first || !second)
        return FAILURE;

    int first_len = strlen(first);
    int second_len = strlen(second);

    // comparing lengths of the strings
    if (first_len > second_len)
        return POS_VALUE;
    else if (first_len < second_len)
        return NEG_VALUE;
    return EQUAL;
}

/*------------------------------------------------------
* Function Name - compare_alphabet
*
* Function Purpose - find out whether first string or second string is alphabetically bigger
*
* Parameters – char *first, *second - two strings to be compared
*
* Return value - -2 in case of a failure, -1 in case second is alphabetically bigger than first,
* 0 in case they are equal and 1 if first's alphabetical order is small than second's
*
-------------------------------------------------------*/
int compare_alphabet (char *first, char *second) {
    if (!first || !second)
        return FAILURE;

    int result = strcmp(first, second); // returns positive/negative value by alphabetical order in case strings not equal

    if (result > 0)
        return POS_VALUE; 
    else if (result < 0)
        return NEG_VALUE;
    return EQUAL;
}

/*------------------------------------------------------
* Function Name - sort
*
* Function Purpose - use bubble sort for the strings given the comparison function, and print the sorted strings
*
* Parameters – void *strings[] - consits 5 strings, int size - 5, their size, and function pointer to compare - either by lengths or alphabetically
*
-------------------------------------------------------*/
void sort (void *strings[], int size, int (*compare)(char*, char*)) {
    int i, j, result;

    for (i = 0; i < size-1; i++) {
        for (j = 0; j < size-1-i; j++) {
            result = compare((char*) strings[j], (char*) strings[j+1]); // must cast to char* which is possible from void
            
            // swap if 1 is returned (which means numbers[j] is bigger than numbers[j+1])
            if (result == POS_VALUE) { 
                swap(&strings[j], &strings[j+1]);
            }
            else if (result == FAILURE)
                return; // In case a comparison failed - stop function immediately
        }
    }

    for (i = 0; i < size; i++) {
        if (strings[i] != NULL) {
            printf_s("%s", (char*)strings[i]);
            if (i < size - 1) { // add comma to print only if not last element
                printf_s(",");
            }
        }
    }
    printf_s("\n");
}

int main () {
    void *strings[NUM_STRINGS];
    int index, (*compare_func)(char*, char*); 

    for (index = 0; index < NUM_STRINGS; index++) {
        printf_s("Enter %d string: ", index+1);
        strings[index] = dyn_scanf();
        // if dyn_scanf fails, null is returned
        if (strings[index] == NULL) {
            printf_s("error reading string input %d \n", index+1);
            return FAILURE;
        }
    }

    // sort by strings lengths
    compare_func = compare_len;
    sort(strings, NUM_STRINGS, compare_func);

    compare_func = compare_alphabet;  // sort by alphabetical order
    sort(strings, NUM_STRINGS, compare_func);

    return 0;
}