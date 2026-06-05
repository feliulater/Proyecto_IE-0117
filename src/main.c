#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_PATH "data/finanzas.db"

void mostrar_menu(void);
int inicializar_base_datos(sqlite3 *db);

int main(void) {
    sqlite3 *db;
    int opcion;

    int rc = sqlite3_open(DB_PATH, &db);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al abrir la base de datos: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    if (inicializar_base_datos(db) != 0) {
        sqlite3_close(db);
        return 1;
    }

    do {
        mostrar_menu();
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida.\n");
            while (getchar() != '\n');
            opcion = 0;
            continue;
        }

        switch (opcion) {
            case 1:
                printf("\nModulo para crear categorias. Se implementara en el siguiente paso.\n");
                break;

            case 2:
                printf("\nModulo para ver categorias. Se implementara en el siguiente paso.\n");
                break;

            case 3:
                printf("\nModulo para registrar ingresos. Se implementara mas adelante.\n");
                break;

            case 4:
                printf("\nModulo para registrar gastos. Se implementara mas adelante.\n");
                break;

            case 5:
                printf("\nModulo para ver movimientos. Se implementara mas adelante.\n");
                break;

            case 6:
                printf("\nModulo para ver saldo actual. Se implementara mas adelante.\n");
                break;

            case 7:
                printf("\nModulo para gastos por categoria. Se implementara mas adelante.\n");
                break;

            case 8:
                printf("\nSaliendo del sistema...\n");
                break;

            default:
                printf("\nOpcion no valida.\n");
                break;
        }

    } while (opcion != 8);

    sqlite3_close(db);

    return 0;
}

void mostrar_menu(void) {
    printf("\n");
    printf("=====================================\n");
    printf(" SISTEMA DE GESTION FINANCIERA\n");
    printf("=====================================\n");
    printf("1. Crear categoria\n");
    printf("2. Ver categorias\n");
    printf("3. Registrar ingreso\n");
    printf("4. Registrar gasto\n");
    printf("5. Ver movimientos\n");
    printf("6. Ver saldo actual\n");
    printf("7. Ver gastos por categoria\n");
    printf("8. Salir\n");
    printf("=====================================\n");
}

int inicializar_base_datos(sqlite3 *db) {
    char *err_msg = NULL;

    const char *sql_categorias =
        "CREATE TABLE IF NOT EXISTS categorias ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "nombre TEXT NOT NULL UNIQUE"
        ");";

    const char *sql_movimientos =
        "CREATE TABLE IF NOT EXISTS movimientos ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "tipo TEXT NOT NULL CHECK(tipo IN ('ingreso', 'gasto')),"
        "fecha TEXT NOT NULL,"
        "categoria_id INTEGER,"
        "descripcion TEXT NOT NULL,"
        "monto REAL NOT NULL CHECK(monto > 0),"
        "FOREIGN KEY(categoria_id) REFERENCES categorias(id)"
        ");";

    int rc = sqlite3_exec(db, sql_categorias, 0, 0, &err_msg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al crear tabla categorias: %s\n", err_msg);
        sqlite3_free(err_msg);
        return 1;
    }

    rc = sqlite3_exec(db, sql_movimientos, 0, 0, &err_msg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al crear tabla movimientos: %s\n", err_msg);
        sqlite3_free(err_msg);
        return 1;
    }

    return 0;
}
