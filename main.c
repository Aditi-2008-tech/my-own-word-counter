#include <stdio.h>
#include <ctype.h>
#include <string.h>

void count_file(FILE *ptr, long long int *byte_count, long long int *word_count, long long int *line_count, long long int *character_count) {
    int ch;
    int inside_word = 0;
    /*This is an important loop codeblock, I need to remember.*/
    while ((ch = fgetc(ptr)) != EOF) {
        (*byte_count)++;
        if (ch == '\n') {
            (*line_count)++;
        }
        if (isspace(ch)) {
            inside_word = 0;
        } else if (inside_word == 0) {
            inside_word = 1;
            (*word_count)++;
        }
        if ((ch & 0xC0) != 0x80) {   //not a contiuation byte, its the beginning of a character
            (*character_count)++;
        }
    }
}

void print_results (char *filename, int flag_c, int flag_l, int flag_w, int flag_m, long long int byte_count, long long int line_count, long long int word_count, long long int character_count) {
    if (flag_l) {printf("%lld ", line_count);}
    if (flag_w) {printf("%lld ", word_count);}
    if (flag_c) {printf("%lld ", byte_count);}
    if (flag_m) {printf("%lld ", character_count);}
    if (filename != NULL) {
        printf("%s", filename);
    }
    printf("\n");
}

int parse_arguments(int argc, char *argv[], int *flag_c, int *flag_w, int *flag_l, int *flag_m, int *file_count) {
    int first_file_index = -1;
    *file_count=0;
    for (int i=1; i<argc; i++) {
        if (argv[i][0] == '-') {
            if (strcmp(argv[i], "-c") == 0) {
                *flag_c = 1;
            } else if (strcmp(argv[i], "-w") == 0) {
                *flag_w = 1;
            } else if (strcmp(argv[i], "-l") == 0) {
                *flag_l = 1;
            } else if (strcmp(argv[i], "-m") == 0) {
                *flag_m = 1;
            } else {
                fprintf(stderr, "Error: Unknown option.");
                return -2;
            }
        }
        
        else {
            if (first_file_index == -1) {
                first_file_index = i;
            }
            (*file_count)++;
        }
    }

    if (!*flag_c && !*flag_w && !*flag_l && !*flag_m) {
        *flag_c = *flag_l = *flag_w = 1;
    }

    return first_file_index;
}

int main(int argc, char *argv[]) {
    //char *filename = NULL;
    int flag_c = 0, flag_w = 0, flag_l = 0, flag_m = 0, file_count = 0;

    int file_start_index = parse_arguments(argc, argv, &flag_c, &flag_w, &flag_l, &flag_m, &file_count);
    if (file_start_index == -2) {
        return 1;
    }

    long long int total_byte_count = 0, total_line_count = 0, total_word_count = 0, total_character_count = 0;

    if (file_count == 0) {
        long long int byte_count = 0, line_count = 0, word_count = 0, character_count = 0;
        count_file(stdin, &byte_count, &word_count, &line_count, &character_count);
        print_results(NULL, flag_c, flag_l, flag_w, flag_m, byte_count, line_count, word_count, character_count);
        
        return 0;
    }

    int files_processed = 0;
    for (int i = file_start_index; files_processed < file_count; i++) {
        if(argv[i][0] == '-') {
            continue;
        }

        char *filename = argv[i];
        files_processed++;

        FILE *ptr = fopen(filename, "rb");
        if (ptr == NULL) {
            fprintf(stderr, "\nError: Could not open file '%s'. Skipping.\n", filename);
            continue;
        }

        long long int byte_count = 0, line_count = 0, word_count = 0, character_count = 0;

        count_file(ptr, &byte_count, &word_count, &line_count, &character_count);
        fclose(ptr);

        print_results(filename, flag_c, flag_l, flag_w, flag_m, byte_count, line_count, word_count, character_count);

        total_byte_count += byte_count;
        total_line_count += line_count;
        total_word_count += word_count;
        total_character_count += character_count;
    }

    if(file_count > 1) {
        if (flag_l) {printf("%lld ", total_line_count);}
        if (flag_w) {printf("%lld ", total_word_count);}
        if (flag_c) {printf("%lld ", total_byte_count);}
        if (flag_m) {printf("%lld ", total_character_count);}
        printf("total\n");
    }

    printf("\n");
    
    return 0;
}