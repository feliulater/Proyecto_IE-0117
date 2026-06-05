#include <stdio.h>
#include <sqlite3.h>

int main(void) {
    sqlite3 *db;
    char *err_msg = NULL;

    int rc = sqlite3_open("data/finanzas.db", &db);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "No se pudo abrir la base de datos: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    const char *sql =
        "CREATE TABLE IF NOT EXISTS categorias ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "nombre TEXT NOT NULL UNIQUE"
        ");";

    rc = sqlite3_exec(db, sql, 0, 0, &err_msg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error SQL: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }

    printf("Conexion exitosa con SQLite.\n");
    printf("Base de datos creada en data/finanzas.db\n");
    printf("Tabla categorias creada correctamente.\n");

    sqlite3_close(db);

    return 0;
}
