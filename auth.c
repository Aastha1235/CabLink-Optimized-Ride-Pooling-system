#include "header.h"

int signup_user() {
    sqlite3_open(DB_PATH, &db);
    char name[50], username[50], password[50];

    printf("Enter Name: ");
    scanf("%s", name);
    printf("Enter Username: ");
    scanf("%s", username);
    printf("Enter Password: ");
    scanf("%s", password);

    char sql[200];
    sprintf(sql, "INSERT INTO users(name, username, password) VALUES('%s','%s','%s');",
            name, username, password);

    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK)
        printf("Error: %s\n", err_msg);
    else
        printf("Signup successful!\n");

    sqlite3_close(db);
    return 1;
}

int login_user() {
    sqlite3_open(DB_PATH, &db);
    char username[50], password[50];
    printf("Username: "); scanf("%s", username);
    printf("Password: "); scanf("%s", password);

    sqlite3_stmt *res;
    char sql[200];
    sprintf(sql, "SELECT id FROM users WHERE username='%s' AND password='%s';",
            username, password);

    int id = 0;
    if (sqlite3_prepare_v2(db, sql, -1, &res, 0) == SQLITE_OK) {
        if (sqlite3_step(res) == SQLITE_ROW)
            id = sqlite3_column_int(res, 0);
    }
    sqlite3_finalize(res);
    sqlite3_close(db);

    if (id) printf("Login successful! (User ID: %d)\n", id);
    else printf("Login failed.\n");

    return id;
}
