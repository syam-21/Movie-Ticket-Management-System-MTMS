#include "auth.h"
#include "file_utils.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

// Hardcoded admin credentials
Admin admins[] = {
    {"admin1", "pass1"},
    {"admin2", "pass2"}
};
int num_admins = sizeof(admins) / sizeof(Admin);

int admin_login(const char* username, const char* password) {
    log_attempt(username, "admin", 0);
    for (int i = 0; i < num_admins; i++) {
        if (strcmp(admins[i].username, username) == 0 && strcmp(admins[i].password, password) == 0) {
            log_attempt(username, "admin", 1);
            return 1;
        }
    }
    return 0;
}

int staff_login(const char* username, const char* password) {
    log_attempt(username, "staff", 0);
    Staff staff[100];
    int count = read_staff(staff, 100);
    for (int i = 0; i < count; i++) {
        if (strcmp(staff[i].name, username) == 0 && strcmp(staff[i].password, password) == 0 && staff[i].is_approved) {
            log_attempt(username, "staff", 1);
            return 1;
        }
    }
    return 0;
}

int user_login(const char* login_id, const char* password) {
    log_attempt(login_id, "user", 0);
    User users[100];
    int count = read_users(users, 100);
    for (int i = 0; i < count; i++) {
        if ((strcmp(users[i].name, login_id) == 0 || strcmp(users[i].phone, login_id) == 0 || strcmp(users[i].email, login_id) == 0) && strcmp(users[i].password, password) == 0) {
            log_attempt(login_id, "user", 1);
            return users[i].id;
        }
    }
    return 0;
}

void register_user() {
    User new_user;
    printf("Enter Full Name: ");
    scanf(" %[^\n]", new_user.name);
    printf("Enter NID: ");
    scanf(" %[^\n]", new_user.nid);
    printf("Enter Phone: ");
    scanf(" %[^\n]", new_user.phone);
    printf("Enter Email: ");
    scanf(" %[^\n]", new_user.email);
    printf("Enter Password: ");
    scanf(" %[^\n]", new_user.password);

    // Simple XOR encryption
    xor_encrypt_decrypt(new_user.password);

    User users[100];
    int count = read_users(users, 100);
    new_user.id = count + 1;

    if (write_user(new_user)) {
        printf("User registered successfully!\n");
    } else {
        printf("Error registering user.\n");
    }
}
