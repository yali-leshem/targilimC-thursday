/*------------------------------------------------------ 
Filename: dynamic_scanf_YaliLeshem.c
Description: dynamic scanf implementation for a secure use
Author: Yali Leshem 
-------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h> // for INT_MAX definition
#include <string.h>

#define SIZE 50
#define DECREAMENT 10

/*------------------------------------------------------
* Function Name - dyn_scanf
*
* Function Purpose - read a sentence from user and store it using dynamic memory allocation *safely*
*
* Return value - Null for failure, otherwise char * representing the string entered by user
*
-------------------------------------------------------*/

char* dyn_scanf(void) {
    char *buffer = NULL;
    int ch, len = 0, capacity = 0;

    while ((ch = getc(stdin)) != EOF && ch != '\n') { // recieve characters from stdin (input)

        if (capacity > INT_MAX - 1 || len > capacity) { // If capacity value invalid - stop program
            if (buffer)
                free(buffer);
            return NULL;
        }

        if (SIZE > 10)
            SIZE -= DECREAMENT; // subtract size by 10, until reaching 10 if predefined value isn't long enough, to avoid many realloc calls

        capacity += SIZE; // enlarge capacity for each character recieved
            
        char *new_buf = (char*) realloc(buffer, capacity);
            
        if (!new_buf) { // if dynamic memory allocation failled
            if (buffer)
                free(buffer); // free buffer if not null
            return NULL;
        }
        buffer = new_buf;
    }

    buffer[len] = (char) ch; // Enter new character into dynamic buffer
    len++;

    if (len == 0) { // If an empty string was inserted
        if (ch == EOF) { // In case end of file - exit program
            if (buffer)
                free(buffer);
            return NULL;
        }

        // otherwise return buffer with '\0' only for empty string
        buffer = (char*) malloc(sizeof(char));
        if (!buffer) // memory allocation failure
            return NULL;
        buffer[0] = '\0';
        return buffer;
    }
    
    char *final_buffer = (char*) realloc(buffer, len + 1); // use realloc for the last '\0' character of string, while ensuring has real length of string

    if (!final_buffer) { // realloc failed case
        if (buffer) 
            free(buffer);
        return NULL;
    }

    final_buffer[len] = '\0'; // add null terminator and return final buffer

    return final_buffer;
}

int main(void) {
    char *string = dyn_scanf();
    if (string) { // ensure string returned is valid (not EOF/empty or NULL)
        printf_s("The string user insrted is: \n %s \n", string); // using printf_s as more secure
        free(string); // free the allocated data
    } else {
        printf_s("Failed to read the string user entered \n");
    }
    return 0;

}

