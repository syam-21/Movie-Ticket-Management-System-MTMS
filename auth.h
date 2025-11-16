#ifndef AUTH_H
#define AUTH_H

#include "structures.h"

// Admin login
int admin_login(const char* username, const char* password);

// Staff login
int staff_login(const char* username, const char* password);

// User login
int user_login(const char* login_id, const char* password);

// User registration
void register_user();

#endif // AUTH_H
