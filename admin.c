#include "admin.h"
#include "file_utils.h"
#include "structures.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void display_movies() {
    Movie movies[100];
    int count = read_movies(movies, 100);
    if (count == 0) {
        print_centered("No movies found.");
        return;
    }

    print_header("Available Movies");
    for (int i = 0; i < count; i++) {
        char movie_info[200];
        sprintf(movie_info, "ID: %d, Name: %s, Genre: %s, Duration: %d mins, Rating: %.1f",
                movies[i].id, movies[i].name, movies[i].genre, movies[i].duration, movies[i].rating);
        print_centered(movie_info);
    }
    print_separator();
}

void admin_menu() {
    int choice;
    do {
        print_header("Admin Menu");
        print_color(ANSI_COLOR_GREEN, "1. Approve Staff Account Requests\n");
        print_color(ANSI_COLOR_GREEN, "2. Add Staff\n");
        print_color(ANSI_COLOR_YELLOW, "3. Edit Staff\n");
        print_color(ANSI_COLOR_RED, "4. Delete Staff\n");
        print_color(ANSI_COLOR_GREEN, "5. Add Movie\n");
        print_color(ANSI_COLOR_BLUE, "6. View Movies\n"); // New option
        print_color(ANSI_COLOR_YELLOW, "7. Edit Movie\n");
        print_color(ANSI_COLOR_RED, "8. Delete Movie\n");
        print_color(ANSI_COLOR_GREEN, "9. Add Showtime\n");
        print_color(ANSI_COLOR_BLUE, "10. View All Bookings\n");
        print_color(ANSI_COLOR_BLUE, "11. Generate Sales & Booking Reports\n");
        print_color(ANSI_COLOR_CYAN, "12. Manage Ticket Prices\n");
        print_color(ANSI_COLOR_CYAN, "13. View System Logs\n");
        print_color(ANSI_COLOR_RED, "0. Logout\n");
        print_separator();
        print_centered("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                approve_staff_requests();
                break;
            case 2:
                add_staff();
                break;
            case 3:
                edit_staff();
                break;
            case 4:
                delete_staff_by_admin();
                break;
            case 5:
                add_movie();
                break;
            case 6: // New case for View Movies
                view_movies_admin();
                break;
            case 7:
                edit_movie();
                break;
            case 8:
                delete_movie_by_admin();
                break;
            case 9:
                add_showtime();
                break;
            case 10:
                view_all_bookings();
                break;
            case 11:
                generate_reports();
                break;
            case 12:
                manage_ticket_prices();
                break;
            case 13:
                view_system_logs();
                break;
            case 0:
                print_centered("Logging out...");
                break;
            default:
                print_centered("Invalid choice. Please try again.");
        }
    } while (choice != 0);
}

void view_movies_admin() {
    display_movies();
}

void approve_staff_requests() {
    Staff requests[100];
    int count = read_staff_requests(requests, 100);
    if (count == 0) {
        print_centered("No pending staff requests.");
        return;
    }

    print_header("Pending Staff Requests");
    for (int i = 0; i < count; i++) {
        char staff_info[200];
        sprintf(staff_info, "ID: %d, Name: %s, Phone: %s, Email: %s", requests[i].id, requests[i].name, requests[i].phone, requests[i].email);
        print_centered(staff_info);
    }
    print_separator();

    int staff_id;
    print_centered("Enter Staff ID to approve (0 to cancel): ");
    scanf("%d", &staff_id);

    if (staff_id == 0) {
        return;
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (requests[i].id == staff_id) {
            requests[i].is_approved = 1;
            if (write_staff(requests[i])) {
                print_centered("Staff approved successfully!");
                // Now remove from requests file
                FILE* f = open_file("staff_requests.dat", "wb");
                for(int j=0; j<count; j++){
                    if(requests[j].id != staff_id)
                        fwrite(&requests[j], sizeof(Staff), 1, f);
                }
                close_file(f);

            } else {
                print_centered("Error approving staff.");
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        print_centered("Staff ID not found.");
    }
}

void add_staff() {
    Staff new_staff;
    printf("Enter Name: ");
    scanf(" %[^\n]", new_staff.name);
    printf("Enter Phone: ");
    scanf(" %[^\n]", new_staff.phone);
    printf("Enter Email: ");
    scanf(" %[^\n]", new_staff.email);
    printf("Enter Password: ");
    scanf(" %[^\n]", new_staff.password);
    new_staff.is_approved = 1;

    Staff staff[100];
    int count = read_staff(staff, 100);
    new_staff.id = count > 0 ? staff[count-1].id + 1 : 1;


    if (write_staff(new_staff)) {
        printf("Staff added successfully!\n");
    } else {
        printf("Error adding staff.\n");
    }
}

void edit_staff() {
    int staff_id;
    printf("Enter Staff ID to edit: ");
    scanf("%d", &staff_id);

    Staff staff[100];
    int count = read_staff(staff, 100);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (staff[i].id == staff_id) {
            printf("Enter new Name: ");
            scanf(" %[^\n]", staff[i].name);
            printf("Enter new Phone: ");
            scanf(" %[^\n]", staff[i].phone);
            printf("Enter new Email: ");
            scanf(" %[^\n]", staff[i].email);
            
            if(update_staff(staff_id, staff[i])){
                 printf("Staff details updated successfully!\n");
            }
            else{
                printf("Error updating staff.\n");
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Staff not found.\n");
    }
}

void delete_staff_by_admin() {
    int staff_id;
    printf("Enter Staff ID to delete: ");
    scanf("%d", &staff_id);

    if (delete_staff(staff_id)) {
        printf("Staff deleted successfully!\n");
    } else {
        printf("Error deleting staff or staff not found.\n");
    }
}

void add_movie() {
    Movie new_movie;
    printf("Enter Movie Name: ");
    scanf(" %[^\n]", new_movie.name);
    printf("Enter Genre: ");
    scanf(" %[^\n]", new_movie.genre);
    printf("Enter Duration (in minutes): ");
    scanf("%d", &new_movie.duration);
    printf("Enter Rating: ");
    scanf("%f", &new_movie.rating);

    Movie movies[100];
    int count = read_movies(movies, 100);
    new_movie.id = count > 0 ? movies[count-1].id + 1 : 1;

    if (write_movie(new_movie)) {
        printf("Movie added successfully!\n");
    } else {
        printf("Error adding movie.\n");
    }
}

void edit_movie() {
    int movie_id;
    printf("Enter Movie ID to edit: ");
    scanf("%d", &movie_id);

    Movie movies[100];
    int count = read_movies(movies, 100);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (movies[i].id == movie_id) {
            printf("Enter new Movie Name: ");
            scanf(" %[^\n]", movies[i].name);
            printf("Enter new Genre: ");
            scanf(" %[^\n]", movies[i].genre);
            printf("Enter new Duration (in minutes): ");
            scanf("%d", &movies[i].duration);
            printf("Enter new Rating: ");
            scanf("%f", &movies[i].rating);

            if(update_movie(movie_id, movies[i])){
                printf("Movie details updated successfully!\n");
            }
            else{
                printf("Error updating movie.\n");
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Movie not found.\n");
    }
}

void delete_movie_by_admin() {
    int movie_id;
    printf("Enter Movie ID to delete: ");
    scanf("%d", &movie_id);

    if (delete_movie(movie_id)) {
        printf("Movie deleted successfully!\n");
    } else {
        printf("Error deleting movie or movie not found.\n");
    }
}

void add_showtime() {
    display_movies(); // Display available movies before asking for movie ID

    Showtime new_showtime;
    print_centered("Enter Movie ID: ");
    scanf("%d", &new_showtime.movie_id);
    print_centered("Enter Hall No: ");
    scanf("%d", &new_showtime.hall_no);
    print_centered("Enter Date (YYYY-MM-DD): ");
    scanf(" %[^\n]", new_showtime.date);
    print_centered("Enter Time (HH:MM): ");
    scanf(" %[^\n]", new_showtime.time);
    print_centered("Enter Price: ");
    scanf("%f", &new_showtime.price);

    Showtime showtimes[100];
    int count = read_showtimes(showtimes, 100);
    new_showtime.id = count > 0 ? showtimes[count-1].id + 1 : 1;

    if (write_showtime(new_showtime)) {
        print_centered("Showtime added successfully!");
    } else {
        print_centered("Error adding showtime.");
    }
}

void view_all_bookings() {
    Booking bookings[100];
    int count = read_bookings(bookings, 100);
    if (count == 0) {
        printf("No bookings found.\n");
        return;
    }

    printf("\n--- All Bookings ---\n");
    for (int i = 0; i < count; i++) {
        printf("Booking ID: %d, User ID: %d, Show ID: %d, Seat No: %d, Price: %.2f, Datetime: %s\n",
               bookings[i].id, bookings[i].user_id, bookings[i].show_id, bookings[i].seat_no, bookings[i].price, bookings[i].datetime);
    }
}

void generate_reports() {
    // This is a placeholder. A more detailed implementation is needed.
    printf("Generating reports...\n");
    printf("Daily Sales: ...\n");
    printf("Movie Popularity: ...\n");
    printf("Staff Performance: ...\n");
}

void manage_ticket_prices() {
    // This is a placeholder. A more detailed implementation is needed.
    printf("Managing ticket prices...\n");
}

void view_system_logs() {
    FILE* log_file = fopen("logs.txt", "r");
    if (log_file == NULL) {
        printf("No logs found.\n");
        return;
    }

    char line[256];
    printf("\n--- System Logs ---\n");
    while (fgets(line, sizeof(line), log_file)) {
        printf("%s", line);
    }
    fclose(log_file);
}
