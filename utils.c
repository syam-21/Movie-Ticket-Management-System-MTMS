#include "utils.h"
#include <stdio.h>
#include <time.h>
#include <string.h>

const char* LOG_FILE = "logs.txt";
const char XOR_KEY = 'K'; // A simple key for XOR encryption
const int TERMINAL_WIDTH = 80;

// Helper function to get the visible length of a string, ignoring ANSI escape codes
int get_visible_length(const char* text) {
    int length = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '\x1b') { // Start of an ANSI escape code
            while (text[i] != '\0' && text[i] != 'm') {
                i++;
            }
            if (text[i] == 'm') {
                continue; // Skip 'm'
            }
        } else {
            length++;
        }
    }
    return length;
}

void log_attempt(const char* username, const char* role, int success) {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    
    fprintf(log_file, "[%d-%02d-%02d %02d:%02d:%02d] ", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
    fprintf(log_file, "Login attempt: Role=%s, Username=%s, Status=%s\n", role, username, success ? "SUCCESS" : "FAILURE");

    fclose(log_file);
}

void xor_encrypt_decrypt(char* data) {
    for (size_t i = 0; i < strlen(data); i++) {
        data[i] = data[i] ^ XOR_KEY;
    }
}

void print_header(const char* title) {
    print_separator();
    char colored_title[100];
    sprintf(colored_title, "%s%s%s", ANSI_COLOR_YELLOW, title, ANSI_COLOR_RESET);
    print_centered(colored_title);
    print_separator();
}

void print_separator() {
    char separator[TERMINAL_WIDTH + 1];
    for (int i = 0; i < TERMINAL_WIDTH; i++) {
        separator[i] = '=';
    }
    separator[TERMINAL_WIDTH] = '\0';
    printf("%s%s%s\n", ANSI_COLOR_CYAN, separator, ANSI_COLOR_RESET);
}

void print_centered(const char* text) {
    int len = get_visible_length(text);
    int padding = (TERMINAL_WIDTH - len) / 2;
    for (int i = 0; i < padding; i++) {
        printf(" ");
    }
    printf("%s\n", text);
}

void print_color(const char* color, const char* text) {
    printf("%s%s%s", color, text, ANSI_COLOR_RESET);
}
