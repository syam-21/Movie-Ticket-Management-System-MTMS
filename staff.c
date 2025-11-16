#include "staff.h"
#include "file_utils.h"
#include "structures.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void staff_menu() {
    int choice;
    do {
        print_header("Staff Menu");
        print_color(ANSI_COLOR_GREEN, "1. Sell Ticket\n");
        print_color(ANSI_COLOR_BLUE, "2. Check Seat Availability\n");
        print_color(ANSI_COLOR_YELLOW, "3. Print Ticket Invoice\n");
        print_color(ANSI_COLOR_RED, "4. Cancel Ticket\n");
        print_color(ANSI_COLOR_RED, "0. Logout\n");
        print_separator();
        print_centered("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                sell_ticket();
                break;
            case 2:
                check_seat_availability();
                break;
            case 3:
                print_ticket_invoice();
                break;
            case 4:
                cancel_ticket();
                break;
            case 0:
                printf("Logging out...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
}

void sell_ticket() {
    Booking new_booking;
    printf("Enter User ID: ");
    scanf("%d", &new_booking.user_id);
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
        printf("Ticket sold successfully!\n");
    } else {
        printf("Error selling ticket.\n");
    }
}

void check_seat_availability() {
    int show_id;
    printf("Enter Show ID to check seat availability: ");
    scanf("%d", &show_id);

    // This is a placeholder. A more detailed implementation is needed 
    // to read from seats.dat and display the seat map.
    printf("Checking seat availability for Show ID %d...\n", show_id);
}

void print_ticket_invoice() {
    int booking_id;
    printf("Enter Booking ID to print invoice: ");
    scanf("%d", &booking_id);

    Booking bookings[100];
    int count = read_bookings(bookings, 100);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (bookings[i].id == booking_id) {
            printf("\n--- Ticket Invoice ---\n");
            printf("Booking ID: %d\n", bookings[i].id);
            printf("User ID: %d\n", bookings[i].user_id);
            printf("Show ID: %d\n", bookings[i].show_id);
            printf("Seat No: %d\n", bookings[i].seat_no);
            printf("Price: %.2f\n", bookings[i].price);
            printf("Booking Time: %s\n", bookings[i].datetime);
            printf("----------------------\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Booking not found.\n");
    }
}

void cancel_ticket() {
    int booking_id;
    printf("Enter Booking ID to cancel: ");
    scanf("%d", &booking_id);

    // This is a placeholder. A more detailed implementation is needed to
    // update seat status and record the cancellation.
    printf("Cancelling ticket for Booking ID %d...\n", booking_id);
}

void staff_registration_request() {
    Staff new_staff;
    printf("Enter Name: ");
    scanf(" %[^\n]", new_staff.name);
    printf("Enter Phone: ");
    scanf(" %[^\n]", new_staff.phone);
    printf("Enter Email: ");
    scanf(" %[^\n]", new_staff.email);
    printf("Enter Password: ");
    scanf(" %[^\n]", new_staff.password);
    new_staff.is_approved = 0;

    Staff staff_req[100];
    int count = read_staff_requests(staff_req, 100);
    new_staff.id = count > 0 ? staff_req[count-1].id + 1 : 1;

    if (write_staff_request(new_staff)) {
        printf("Staff registration request submitted successfully!\n");
    } else {
        printf("Error submitting staff registration request.\n");
    }
}
