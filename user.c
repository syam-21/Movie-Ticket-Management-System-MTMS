#include "user.h"
#include "file_utils.h"
#include "structures.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void user_menu(int user_id) {
    int choice;
    do {
        print_header("User Menu");
        print_color(ANSI_COLOR_BLUE, "1. View Movies & Showtimes\n");
        print_color(ANSI_COLOR_GREEN, "2. Book Tickets\n");
        print_color(ANSI_COLOR_YELLOW, "3. View Booking History\n");
        print_color(ANSI_COLOR_RED, "4. Cancel Booking\n");
        print_color(ANSI_COLOR_CYAN, "5. Download Ticket\n");
        print_color(ANSI_COLOR_RED, "0. Logout\n");
        print_separator();
        print_centered("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                view_movies_and_showtimes();
                break;
            case 2:
                book_tickets(user_id);
                break;
            case 3:
                view_booking_history(user_id);
                break;
            case 4:
                cancel_booking(user_id);
                break;
            case 5:
                download_ticket(user_id);
                break;
            case 0:
                printf("Logging out...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
}

void view_movies_and_showtimes() {
    Movie movies[100];
    int movie_count = read_movies(movies, 100);
    Showtime showtimes[100];
    int showtime_count = read_showtimes(showtimes, 100);

    printf("\n--- Movies ---\n");
    for (int i = 0; i < movie_count; i++) {
        printf("ID: %d, Name: %s, Genre: %s, Duration: %d mins, Rating: %.1f\n",
               movies[i].id, movies[i].name, movies[i].genre, movies[i].duration, movies[i].rating);
    }

    printf("\n--- Showtimes ---\n");
    for (int i = 0; i < showtime_count; i++) {
        printf("ID: %d, Movie ID: %d, Hall: %d, Date: %s, Time: %s, Price: %.2f\n",
               showtimes[i].id, showtimes[i].movie_id, showtimes[i].hall_no, showtimes[i].date, showtimes[i].time, showtimes[i].price);
    }
}

void book_tickets(int user_id) {
    Booking new_booking;
    new_booking.user_id = user_id;
    printf("Enter Show ID: ");
    scanf("%d", &new_booking.show_id);
    printf("Enter Seat No: ");
    scanf("%d", &new_booking.seat_no);

    Showtime showtimes[100];
    int show_count = read_showtimes(showtimes, 100);
    int found = 0;
    for(int i=0; i<show_count; i++){
        if(showtimes[i].id == new_booking.show_id){
            new_booking.price = showtimes[i].price;
            found = 1;
            break;
        }
    }

    if(!found){
        printf("Show not found.\n");
        return;
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(new_booking.datetime, "%d-%02d-%02d %02d:%02d:%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);

    Booking bookings[100];
    int booking_count = read_bookings(bookings, 100);
    new_booking.id = booking_count > 0 ? bookings[booking_count-1].id + 1 : 1;

    if (write_booking(new_booking)) {
        printf("Ticket booked successfully!\n");
    } else {
        printf("Error booking ticket.\n");
    }
}

void view_booking_history(int user_id) {
    Booking bookings[100];
    int count = read_bookings(bookings, 100);
    int found = 0;

    printf("\n--- Your Booking History ---\n");
    for (int i = 0; i < count; i++) {
        if (bookings[i].user_id == user_id) {
            printf("Booking ID: %d, Show ID: %d, Seat No: %d, Price: %.2f, Datetime: %s\n",
                   bookings[i].id, bookings[i].show_id, bookings[i].seat_no, bookings[i].price, bookings[i].datetime);
            found = 1;
        }
    }

    if (!found) {
        printf("No booking history found.\n");
    }
}

void cancel_booking(int user_id) {
    int booking_id;
    printf("Enter Booking ID to cancel: ");
    scanf("%d", &booking_id);

    // This is a placeholder. A more detailed implementation is needed.
    printf("Cancelling booking for Booking ID %d...\n", booking_id);
}

void download_ticket(int user_id) {
    int booking_id;
    printf("Enter Booking ID to download ticket: ");
    scanf("%d", &booking_id);

    // This is a placeholder. In a real CLI app, you might generate a text file.
    printf("Downloading ticket for Booking ID %d...\n", booking_id);
}
