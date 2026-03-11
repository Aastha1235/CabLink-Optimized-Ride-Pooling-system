#include "header.h"


void save_ride_history(int user_id, int cab_id, char *pickup, char *destination) {
    sqlite3_open(DB_PATH, &db);

    
    char sql[300];
    sprintf(sql, "INSERT INTO ride_history(user_id, cab_id, pickup, destination, ride_time, ride_date) "
             "VALUES(%d, %d, '%s', '%s', time('now', 'localtime'), date('now', 'localtime'));",
        user_id, cab_id, pickup, destination);


    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK)
        printf("Error saving ride history: %s\n", err_msg);
    else
        printf("Ride history recorded successfully.\n");

    sqlite3_close(db);
}

void view_ride_history(int user_id) {
    sqlite3_open(DB_PATH, &db);

    char sql[200];
    sprintf(sql, "SELECT cab_id, pickup, destination, ride_time, ride_date FROM ride_history WHERE user_id=%d;", user_id);

    sqlite3_stmt *res;
    int rc = sqlite3_prepare_v2(db, sql, -1, &res, 0);

    if (rc != SQLITE_OK) {
        printf("Failed to fetch ride history: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return;
    }

    printf("\n--- Ride History for User %d ---\n", user_id);
    printf("%-8s %-12s %-12s %-12s %-12s\n", "Cab_ID", "Pickup", "Destination", "Ride Time", "Ride Date");
    printf("------------------------------------------------------------\n");

    int found = 0;
    while (sqlite3_step(res) == SQLITE_ROW) {
        found = 1;
        int cab_id = sqlite3_column_int(res, 0);
        const unsigned char *pickup = sqlite3_column_text(res, 1);
        const unsigned char *dest = sqlite3_column_text(res, 2);
        const unsigned char *time = sqlite3_column_text(res, 3);
        const unsigned char *date = sqlite3_column_text(res, 4);

        printf("%-8d %-12s %-12s %-12s %-12s\n", cab_id, pickup, dest, time, date);
    }

    if (!found)
        printf("No ride history found.\n");

    sqlite3_finalize(res);
    sqlite3_close(db);
}
