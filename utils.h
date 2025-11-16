#ifndef UTILS_H
#define UTILS_H

// ANSI color codes
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

// Logging function
void log_attempt(const char* username, const char* role, int success);

// Password encryption/decryption
void xor_encrypt_decrypt(char* data);

// Design functions
void print_header(const char* title);
void print_separator();
void print_centered(const char* text);
void print_color(const char* color, const char* text);

#endif // UTILS_H
