#include "header.h"

int distance_between(char *p1, char *p2) {
    sqlite3_open(DB_PATH, &db);
    sqlite3_stmt *res;
    char sql[200];
    sprintf(sql, "SELECT distance FROM distances WHERE from_place='%s' AND to_place='%s';", p1, p2);

    int dist = 999;
    if (sqlite3_prepare_v2(db, sql, -1, &res, 0) == SQLITE_OK) {
        if (sqlite3_step(res) == SQLITE_ROW)
            dist = sqlite3_column_int(res, 0);
    }
    sqlite3_finalize(res);
    sqlite3_close(db);
    return dist;
}

int allocate_cab(RideRequest *request) {
    sqlite3_open(DB_PATH, &db);
    sqlite3_stmt *res;
    char sql[200];
    sprintf(sql, "SELECT cab_id, current_location FROM cabs WHERE available=1;");

    int nearest_cab = -1, min_dist = 999;

    if (sqlite3_prepare_v2(db, sql, -1, &res, 0) == SQLITE_OK) {
        while (sqlite3_step(res) == SQLITE_ROW) {
            int cab_id = sqlite3_column_int(res, 0);
            const char *loc = (const char *)sqlite3_column_text(res, 1);
            int dist = distance_between((char *)loc, request->pickup);
            if (dist < min_dist) {
                min_dist = dist;
                nearest_cab = cab_id;
            }
        }
    }
    sqlite3_finalize(res);

    if (nearest_cab == -1) {
        printf("No cab available currently.\n");
        sqlite3_close(db);
        return 0;
    }

    char update[200];
    sprintf(update, "UPDATE cabs SET available=0, current_location='%s' WHERE cab_id=%d;",
            request->destination, nearest_cab);
    sqlite3_exec(db, update, 0, 0, &err_msg);

    printf("Cab #%d allocated. Distance = %d km\n", nearest_cab, min_dist);
    sqlite3_close(db);
    return nearest_cab;
}

int check_smart_share(RideRequest *new_request, RideRequest *queue) {
    RideRequest *temp = queue;
    while (temp) {
        if (strcmp(temp->destination, new_request->destination) == 0) {
            int dist1 = distance_between(temp->pickup, temp->destination);
            int dist2 = distance_between(new_request->pickup, new_request->destination);
            if (abs(dist1 - dist2) <= 2) {
                printf("Smart Ride Sharing possible between User %d and %d.\n",
                       temp->user_id, new_request->user_id);
                return 1;
            }
        }
        temp = temp->next;
    }
    return 0;
}
