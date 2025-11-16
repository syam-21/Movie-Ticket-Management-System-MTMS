#include "file_utils.h"
#include <stdio.h>
#include <string.h>

const char* STAFF_REQUESTS_FILE = "staff_requests.dat";
const char* STAFF_FILE = "staff.dat";
const char* USERS_FILE = "users.dat";
const char* MOVIES_FILE = "movies.dat";
const char* SHOWS_FILE = "shows.dat";
const char* BOOKINGS_FILE = "bookings.dat";
const char* CANCELLATIONS_FILE = "cancellations.dat";

FILE* open_file(const char* filename, const char* mode) {
    FILE* file = fopen(filename, mode);
    if (file == NULL) {
        perror("Error opening file");
    }
    return file;
}

void close_file(FILE* file) {
    if (file != NULL) {
        fclose(file);
    }
}

int write_staff_request(Staff staff) {
    FILE* file = open_file(STAFF_REQUESTS_FILE, "ab");
    if (file == NULL) {
        return 0;
    }
    fwrite(&staff, sizeof(Staff), 1, file);
    close_file(file);
    return 1;
}

int read_staff_requests(Staff staff[], int max_requests) {
    FILE* file = open_file(STAFF_REQUESTS_FILE, "rb");
    if (file == NULL) {
        return 0;
    }
    int count = 0;
    while (count < max_requests && fread(&staff[count], sizeof(Staff), 1, file) == 1) {
        count++;
    }
    close_file(file);
    return count;
}

int write_staff(Staff staff) {
    FILE* file = open_file(STAFF_FILE, "ab");
    if (file == NULL) {
        return 0;
    }
    fwrite(&staff, sizeof(Staff), 1, file);
    close_file(file);
    return 1;
}

int read_staff(Staff staff[], int max_staff) {
    FILE* file = open_file(STAFF_FILE, "rb");
    if (file == NULL) {
        return 0;
    }
    int count = 0;
    while (count < max_staff && fread(&staff[count], sizeof(Staff), 1, file) == 1) {
        count++;
    }
    close_file(file);
    return count;
}

int update_staff(int staff_id, Staff updated_staff) {
    FILE* file = open_file(STAFF_FILE, "rb+");
    if (file == NULL) {
        return 0;
    }
    Staff current_staff;
    int found = 0;
    while (fread(&current_staff, sizeof(Staff), 1, file) == 1) {
        if (current_staff.id == staff_id) {
            fseek(file, -sizeof(Staff), SEEK_CUR);
            fwrite(&updated_staff, sizeof(Staff), 1, file);
            found = 1;
            break;
        }
    }
    close_file(file);
    return found;
}

int delete_staff(int staff_id) {
    FILE* original_file = open_file(STAFF_FILE, "rb");
    if (original_file == NULL) {
        return 0;
    }

    FILE* temp_file = open_file("temp.dat", "wb");
    if (temp_file == NULL) {
        close_file(original_file);
        return 0;
    }

    Staff current_staff;
    int found = 0;
    while (fread(&current_staff, sizeof(Staff), 1, original_file) == 1) {
        if (current_staff.id != staff_id) {
            fwrite(&current_staff, sizeof(Staff), 1, temp_file);
        } else {
            found = 1;
        }
    }

    close_file(original_file);
    close_file(temp_file);

    remove(STAFF_FILE);
    rename("temp.dat", STAFF_FILE);

    return found;
}


int write_user(User user) {
    FILE* file = open_file(USERS_FILE, "ab");
    if (file == NULL) {
        return 0;
    }
    fwrite(&user, sizeof(User), 1, file);
    close_file(file);
    return 1;
}

int read_users(User users[], int max_users) {
    FILE* file = open_file(USERS_FILE, "rb");
    if (file == NULL) {
        return 0;
    }
    int count = 0;
    while (count < max_users && fread(&users[count], sizeof(User), 1, file) == 1) {
        count++;
    }
    close_file(file);
    return count;
}

int write_movie(Movie movie) {
    FILE* file = open_file(MOVIES_FILE, "ab");
    if (file == NULL) {
        return 0;
    }
    fwrite(&movie, sizeof(Movie), 1, file);
    close_file(file);
    return 1;
}

int read_movies(Movie movies[], int max_movies) {
    FILE* file = open_file(MOVIES_FILE, "rb");
    if (file == NULL) {
        return 0;
    }
    int count = 0;
    while (count < max_movies && fread(&movies[count], sizeof(Movie), 1, file) == 1) {
        count++;
    }
    close_file(file);
    return count;
}

int update_movie(int movie_id, Movie updated_movie) {
    FILE* file = open_file(MOVIES_FILE, "rb+");
    if (file == NULL) {
        return 0;
    }
    Movie current_movie;
    int found = 0;
    while (fread(&current_movie, sizeof(Movie), 1, file) == 1) {
        if (current_movie.id == movie_id) {
            fseek(file, -sizeof(Movie), SEEK_CUR);
            fwrite(&updated_movie, sizeof(Movie), 1, file);
            found = 1;
            break;
        }
    }
    close_file(file);
    return found;
}

int delete_movie(int movie_id) {
    FILE* original_file = open_file(MOVIES_FILE, "rb");
    if (original_file == NULL) {
        return 0;
    }

    FILE* temp_file = open_file("temp.dat", "wb");
    if (temp_file == NULL) {
        close_file(original_file);
        return 0;
    }

    Movie current_movie;
    int found = 0;
    while (fread(&current_movie, sizeof(Movie), 1, original_file) == 1) {
        if (current_movie.id != movie_id) {
            fwrite(&current_movie, sizeof(Movie), 1, temp_file);
        } else {
            found = 1;
        }
    }

    close_file(original_file);
    close_file(temp_file);

    remove(MOVIES_FILE);
    rename("temp.dat", MOVIES_FILE);

    return found;
}

int write_showtime(Showtime showtime) {
    FILE* file = open_file(SHOWS_FILE, "ab");
    if (file == NULL) {
        return 0;
    }
    fwrite(&showtime, sizeof(Showtime), 1, file);
    close_file(file);
    return 1;
}

int read_showtimes(Showtime showtimes[], int max_showtimes) {
    FILE* file = open_file(SHOWS_FILE, "rb");
    if (file == NULL) {
        return 0;
    }
    int count = 0;
    while (count < max_showtimes && fread(&showtimes[count], sizeof(Showtime), 1, file) == 1) {
        count++;
    }
    close_file(file);
    return count;
}

int write_booking(Booking booking) {
    FILE* file = open_file(BOOKINGS_FILE, "ab");
    if (file == NULL) {
        return 0;
    }
    fwrite(&booking, sizeof(Booking), 1, file);
    close_file(file);
    return 1;
}

int read_bookings(Booking bookings[], int max_bookings) {
    FILE* file = open_file(BOOKINGS_FILE, "rb");
    if (file == NULL) {
        return 0;
    }
    int count = 0;
    while (count < max_bookings && fread(&bookings[count], sizeof(Booking), 1, file) == 1) {
        count++;
    }
    close_file(file);
    return count;
}

int write_cancellation(Cancellation cancellation) {
    FILE* file = open_file(CANCELLATIONS_FILE, "ab");
    if (file == NULL) {
        return 0;
    }
    fwrite(&cancellation, sizeof(Cancellation), 1, file);
    close_file(file);
    return 1;
}

int read_cancellations(Cancellation cancellations[], int max_cancellations) {
    FILE* file = open_file(CANCELLATIONS_FILE, "rb");
    if (file == NULL) {
        return 0;
    }
    int count = 0;
    while (count < max_cancellations && fread(&cancellations[count], sizeof(Cancellation), 1, file) == 1) {
        count++;
    }
    close_file(file);
    return count;
}
