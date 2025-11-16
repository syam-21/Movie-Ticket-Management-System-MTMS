#include <stdio.h>
#include "admin.h"
#include "staff.h"
#include "user.h"
#include "auth.h"
#include "utils.h"

void main_menu();

int main() {
    print_header("MOVIE TICKET MANAGEMENT SYSTEM");
    main_menu();
    return 0;
}

void main_menu() {
    int choice;
    char username[50], password[50];
    int user_id;

    do {
        print_separator();
        print_color(ANSI_COLOR_GREEN, "1. Admin Login\n");
        print_color(ANSI_COLOR_BLUE, "2. Staff Login\n");
        print_color(ANSI_COLOR_MAGENTA, "3. User Login\n");
        print_color(ANSI_COLOR_CYAN, "4. User Registration\n");
        print_color(ANSI_COLOR_YELLOW, "5. Staff Registration Request\n");
        print_color(ANSI_COLOR_RED, "0. Exit\n");
        print_separator();
        print_centered("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                print_header("Admin Login");
                printf("Enter Admin Username: ");
                scanf("%s", username);
                printf("Enter Admin Password: ");
                scanf("%s", password);
                if (admin_login(username, password)) {
                    printf("Admin login successful!\n");
                    admin_menu();
                } else {
                    printf("Invalid admin credentials.\n");
                }
                break;
            case 2:
                print_header("Staff Login");
                printf("Enter Staff Username: ");
                scanf("%s", username);
                printf("Enter Staff Password: ");
                scanf("%s", password);
                if (staff_login(username, password)) {
                    printf("Staff login successful!\n");
                    staff_menu();
                } else {
                    printf("Invalid staff credentials or account not approved.\n");
                }
                break;
            case 3:
                print_header("User Login");
                printf("Enter Username/Phone/Email: ");
                scanf("%s", username);
                printf("Enter Password: ");
                scanf("%s", password);
                user_id = user_login(username, password);
                if (user_id) {
                    printf("User login successful!\n");
                    user_menu(user_id);
                } else {
                    printf("Invalid user credentials.\n");
                }
                break;
            case 4:
                print_header("User Registration");
                register_user();
                break;
            case 5:
                print_header("Staff Registration Request");
                staff_registration_request();
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
}
