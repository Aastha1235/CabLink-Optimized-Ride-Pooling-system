#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Change path as needed
#define DB_PATH "database.db"

// ---- Structs ----
typedef struct RideRequest {
    int user_id;
    char pickup[50];
    char destination[50];
    struct RideRequest *next;
} RideRequest;

// ---- Global variables ----
extern sqlite3 *db;
extern char *err_msg;

// ---- Function Declarations ----
void create_tables();
void insert_default_data();

int signup_user();
int login_user();

RideRequest *enqueue_request(RideRequest *head, int user_id, char pickup[], char destination[]);
RideRequest *dequeue_request(RideRequest **head);

int allocate_cab(RideRequest *request);
int distance_between(char *p1, char *p2);
int check_smart_share(RideRequest *new_request, RideRequest *queue);
void save_ride_history(int user_id, int cab_id, char *pickup, char *destination);
void view_ride_history(int user_id);
RideRequest *cancel_ride(RideRequest *head, int user_id);




#endif
