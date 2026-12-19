#include "readers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>

bool is_yes_or_blank(char *str) {
    return (!strcmp(str, "")
        || !strcmp(str, "y")
        || !strcmp(str, "Y")
        || !strcmp(str, "yes")
        || !strcmp(str, "Yes")
        || !strcmp(str, "YES")
        );
}

void print_value(char *path, char *exam_date, char *q_n, char *value) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        printf("Error: Unable to open the file.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);
    if (size < 0) {
        fprintf(stderr, "Error: could not get file size.\n");
        fclose(fp);
        return;
    }

    char *buffer = malloc(size + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Error: out of memory.\n");
        fclose(fp);
        return;
    }

    size_t len = fread(buffer, 1, size, fp);
    buffer[len] = '\0';
    fclose(fp);

    // Parse JSON:

    cJSON *json = cJSON_Parse(buffer);
    if (json == NULL) {
        const char *error_ptr = cJSON_GetErrorPtr();
        if (error_ptr != NULL) {
            fprintf(stderr, "Parse error near: %s\n", error_ptr);
        }
        free(buffer);
        return;
    }
    free(buffer);

    // Retrieve JSON object:

    cJSON *date = cJSON_GetObjectItemCaseSensitive(json, exam_date);
    if (date == NULL) {
        fprintf(stderr, "No exam with key \"%s\"\n", exam_date);
        cJSON_Delete(json);
        return;
    }

    cJSON *q = cJSON_GetObjectItemCaseSensitive(date, q_n);
    if (q == NULL) {
        fprintf(stderr, "Exam has no key \"%s\"\n", q_n);
        cJSON_Delete(json);
        return;
    }

    cJSON *text = cJSON_GetObjectItemCaseSensitive(q, value);
    if (cJSON_IsString(text)) {
        printf("\n%s:\n%s\n", value, text->valuestring);
    }

    // delete the JSON object
    cJSON_Delete(json);
}