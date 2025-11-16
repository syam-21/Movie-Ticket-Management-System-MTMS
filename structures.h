#ifndef STRUCTURES_H
#define STRUCTURES_H

// Admin Structure (Hardcoded)
typedef struct {
    char username[50];
    char password[50];
} Admin;

// Staff Structure
typedef struct {
    int id;
    char name[50];
    char phone[15];
    char email[50];
    char password[50];
    int is_approved; // 0 for pending, 1 for approved
} Staff;

// User/Customer Structure
typedef struct {
    int id;
    char name[50];
    char nid[20];
    char phone[15];
    char email[50];
    char password[50];
} User;

// Movie Structure
typedef struct {
    int id;
    char name[100];
    char genre[50];
    int duration; // in minutes
    float rating;
} Movie;

// Showtime Structure
typedef struct {
    int id;
    int movie_id;
    int hall_no;
    char date[20];
    char time[20];
    float price;
} Showtime;

// Seat Structure
typedef struct {
    int show_id;
    int seat_no;
    int status; // 0 for free, 1 for booked
} Seat;

// Booking Structure
typedef struct {
    int id;
    int user_id;
    int show_id;
    int seat_no;
    float price;
    char datetime[50];
} Booking;

// Cancellation Structure
typedef struct {
    int id;
    int booking_id;
    char datetime[50];
} Cancellation;

#endif // STRUCTURES_H
