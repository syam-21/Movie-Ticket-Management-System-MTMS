#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdio.h>
#include "structures.h"

// Generic function to open a file
FILE* open_file(const char* filename, const char* mode);

// Generic function to close a file
void close_file(FILE* file);

// Functions for specific data files
int write_staff_request(Staff staff);
int read_staff_requests(Staff staff[], int max_requests);
int write_staff(Staff staff);
int read_staff(Staff staff[], int max_staff);
int update_staff(int staff_id, Staff updated_staff);
int delete_staff(int staff_id);

int write_user(User user);
int read_users(User users[], int max_users);

int write_movie(Movie movie);
int read_movies(Movie movies[], int max_movies);
int update_movie(int movie_id, Movie updated_movie);
int delete_movie(int movie_id);

int write_showtime(Showtime showtime);
int read_showtimes(Showtime showtimes[], int max_showtimes);

int write_booking(Booking booking);
int read_bookings(Booking bookings[], int max_bookings);

int write_cancellation(Cancellation cancellation);
int read_cancellations(Cancellation cancellations[], int max_cancellations);

#endif // FILE_UTILS_H
