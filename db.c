#include "header.h"

sqlite3 *db;
char *err_msg = 0;

void create_tables() {
    int rc = sqlite3_open(DB_PATH, &db);
    if (rc != SQLITE_OK) {
        printf("DB open error: %s\n", sqlite3_errmsg(db));
        return;
    }

    const char *sql_users =
        "CREATE TABLE IF NOT EXISTS users("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT, username TEXT UNIQUE, password TEXT);";

    const char *sql_places =
        "CREATE TABLE IF NOT EXISTS places("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT);";

    const char *sql_distances =
        "CREATE TABLE IF NOT EXISTS distances("
        "from_place TEXT, to_place TEXT, distance INTEGER);";

    const char *sql_cabs =
        "CREATE TABLE IF NOT EXISTS cabs("
        "cab_id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "current_location TEXT,"
        "available INTEGER);";

    const char *sql_history =
    "CREATE TABLE IF NOT EXISTS ride_history("
    "ride_id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "user_id INTEGER,"
    "cab_id INTEGER,"
    "pickup TEXT,"
    "destination TEXT,"
    "ride_time TEXT,"
    "ride_date TEXT);";


    sqlite3_exec(db, sql_users, 0, 0, &err_msg);
    sqlite3_exec(db, sql_places, 0, 0, &err_msg);
    sqlite3_exec(db, sql_distances, 0, 0, &err_msg);
    sqlite3_exec(db, sql_cabs, 0, 0, &err_msg);
    sqlite3_exec(db, sql_history, 0, 0, &err_msg);

    sqlite3_close(db);
}

void insert_default_data() {
    sqlite3_open(DB_PATH, &db);

    sqlite3_exec(db, "DELETE FROM places;", 0, 0, &err_msg);
    sqlite3_exec(db, "DELETE FROM distances;", 0, 0, &err_msg);
    sqlite3_exec(db, "DELETE FROM cabs;", 0, 0, &err_msg);

    // Insert 5 places
    const char *places[] = {"PlaceA","PlaceB","PlaceC","PlaceD","PlaceE"};
    for(int i=0;i<5;i++){
        char sql[100];
        sprintf(sql,"INSERT INTO places(name) VALUES('%s');", places[i]);
        sqlite3_exec(db, sql, 0, 0, &err_msg);
    }

    // Distances (symmetric)
    const char *sql_dist[] = {
        "INSERT INTO distances VALUES('PlaceA','PlaceB',1);",
        "INSERT INTO distances VALUES('PlaceB','PlaceA',1);",
        "INSERT INTO distances VALUES('PlaceB','PlaceC',7);",
        "INSERT INTO distances VALUES('PlaceC','PlaceB',7);",
        "INSERT INTO distances VALUES('PlaceC','PlaceD',6);",
        "INSERT INTO distances VALUES('PlaceD','PlaceC',6);",
        "INSERT INTO distances VALUES('PlaceD','PlaceE',8);",
        "INSERT INTO distances VALUES('PlaceE','PlaceD',8);",
        "INSERT INTO distances VALUES('PlaceA','PlaceC',10);",
        "INSERT INTO distances VALUES('PlaceC','PlaceA',10);"
    };
    for(int i=0;i<10;i++) sqlite3_exec(db, sql_dist[i], 0, 0, &err_msg);

    // Insert 5 cabs
    for(int i=1;i<=5;i++){
        char sql[100];
        sprintf(sql, "INSERT INTO cabs(current_location, available) VALUES('Place%c',1);", 'A'+i-1);
        sqlite3_exec(db, sql, 0, 0, &err_msg);
    }

    sqlite3_close(db);
    printf("Database populated with sample data.\n");
}
