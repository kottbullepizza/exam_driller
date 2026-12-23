#include <stdio.h>
#include <stdlib.h>
#include <ctype.h> // for isspace
#include <string.h>
#include "readers.h"

int main(void) {
    /*
     *  1) Retrieve and print psudo-random question from questions.json
        (Future) 2) Take in input of user-answer
        2) Retrieve and print solution for the corresponding question
     */
    
    char *line = NULL;
    size_t cap = 0;
    ssize_t n = 0;


    printf("Path: ");
    n = getline(&line, &cap, stdin);
    line[strcspn(line, "\n")] = '\0'; // strips '\n'
    char *path = strdup(line[0] == '\0' ? "haskell-exams.json" : line);
    printf("Path chosen: %s\n", path);
    print_exam_dates(path);

    printf("Exam date (YYYY-MM-DD): ");
    n = getline(&line, &cap, stdin);
    line[strcspn(line, "\n")] = '\0'; // strips '\n'
    char exam_date[n];
    strcpy(exam_date, line);

    printf("Question number (n): ");
    n = getline(&line, &cap, stdin);
    line[strcspn(line, "\n")] = '\0'; // strips '\n'
    char q_n[n + 2];
    q_n[0] = 'q';
    strcpy(q_n + 1, line);

    printf("Question or answer (q/a): ");
    n = getline(&line, &cap, stdin);
    line[strcspn(line, "\n")] = '\0'; // strips '\n'
    char *value = strcmp(line, "a") == 0 ? "answer" : "question";

    print_value(path, exam_date, q_n, value);

    while (true) {
        if(strcmp(value, "question") == 0) {
            printf("Want to view the answer (y/n)? ");
            n = getline(&line, &cap, stdin);
            line[strcspn(line, "\n")] = '\0'; // strips '\n'
            if (is_yes_or_blank(line)) {
                print_value(path, exam_date, q_n, "answer");
            }
        }

        printf("Want to continue (y/n)? ");
        n = getline(&line, &cap, stdin);
        line[strcspn(line, "\n")] = '\0'; // strips '\n'
        if (is_yes_or_blank(line)) {
            printf("Question number (n): ");
            n = getline(&line, &cap, stdin);
            line[strcspn(line, "\n")] = '\0'; // strips '\n'
            //q_n[n + 2];
            q_n[0] = 'q';
            strcpy(q_n + 1, line);
            
            value = "question";
            print_value(path, exam_date, q_n, value);
        } else {
            break;
        }
    }
    
    free(path);
    free(line);
    return 0;
}
