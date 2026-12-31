#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int valid_sensor(const char *s) {
    return strcmp(s, "voltage") == 0 || strcmp(s, "current") == 0 ||
           strcmp(s, "temperature") == 0;
}

int valid_status(const char *s) {
    return strcmp(s, "open") == 0 || strcmp(s, "pending") == 0 ||
           strcmp(s, "closed") == 0;
}

int valid_number(const char *text) {
    char *end;
    strtod(text, &end);
    return end != text && *end == '\0';
}

void check_file(const char *name) {
    char line[256];
    char id[32], time[32], sensor[32], value[32], limit[32], status[32];
    FILE *file = fopen(name, "r");

    printf("--- %s ---\n", name);
    if (file == NULL) {
        printf("Cannot open file\n");
        return;
    }
    if (fgets(line, sizeof line, file) == NULL) {   /* heading row */
        printf("REJECTED: file is empty\n");
        fclose(file);
        return;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        int count = sscanf(line,
            "%31[^,],%31[^,],%31[^,],%31[^,],%31[^,],%31[^,\r\n]",
            id, time, sensor, value, limit, status);

        if (count != 6)
            printf("REJECTED: missing field: %s", line);
        else if (!valid_sensor(sensor))
            printf("%s REJECTED: unknown sensor\n", id);
        else if (!valid_number(value))
            printf("%s REJECTED: value is not a number\n", id);
        else if (!valid_number(limit))
            printf("%s REJECTED: threshold is not a number\n", id);
        else if (!valid_status(status))
            printf("%s REJECTED: unknown status\n", id);
        else
            printf("%s ACCEPTED\n", id);
    }
    fclose(file);
}

int main(void) {
    check_file("practice-data.csv");
    check_file("test.csv");
    check_file("synthetic-data.csv");
    return 0;
}
