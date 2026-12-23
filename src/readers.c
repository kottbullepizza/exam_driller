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

static cJSON *load_json(const char *path) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open %s\n", path);
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);
    if (size < 0) {
        fclose(fp);
        return NULL;
    }

    char *buffer = malloc((size_t)size + 1);
    if (buffer == NULL) {
        fclose(fp);
        return NULL;
    }
    size_t len = fread(buffer, 1, (size_t)size, fp);
    buffer[len] = '\0';
    fclose(fp);

    cJSON *root = cJSON_Parse(buffer);
    if (root == NULL) {
        const char *err = cJSON_GetErrorPtr();
        fprintf(stderr, "Parse error near: %.40s\n", err ? err : "?");
    }
    free(buffer);
    return root;
}

void print_exam_dates(const char *path) {
    cJSON *root = load_json(path);
    if (root == NULL)
        return;

    if (!cJSON_IsObject(root)) {
        fprintf(stderr, "Error: %s does not contain a JSON object\n", path);
        cJSON_Delete(root);
        return;
    }

    printf("Available exams:\n");
    cJSON *exam;
    cJSON_ArrayForEach(exam, root) {
        printf("  %s (%d questions)\n", exam->string, cJSON_GetArraySize(exam));
    }

    cJSON_Delete(root);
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
