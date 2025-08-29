#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Input.h"

int get_int_from_user() {
    char buffer[10];
    
    if (fgets(buffer, sizeof buffer, stdin) == NULL) {
        perror("Error in get_int_from_user. (fgets)\n");
        exit(1);
    }

    int index = strcspn(buffer, "\n");
    buffer[index] = '\0';

    int number;
    if (sscanf(buffer, "%d", &number) == EOF) {
        perror("Error in get_int_from_user. (sscanf)\n");
        exit(1);
    }

    return number;
}