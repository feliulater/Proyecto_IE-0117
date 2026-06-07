#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_PATH "data/finanzas.db"
#define MAX_INPUT 100

void mostrar_menu(void);
void limpiar_buffer(void);
void leer_linea(char *buffer, size_t size);

int inicializar_base_datos(sqlite3 *db);

void crear_categoria(sqlite3 *db);
void ver_categorias(sqlite3 *db);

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
            printf("\nEntrada invalida. Debe ingresar un numero.\n");
            limpiar_buffer();
            opcion = 0;
            continue;
        }

        limpiar_buffer();

        switch (opcion) {
            case 1:
                crear_categoria(db);
                break;

            case 2:
                ver_categorias(db);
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

void limpiar_buffer(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void leer_linea(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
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

void crear_categoria(sqlite3 *db) {
    char nombre[MAX_INPUT];
    sqlite3_stmt *stmt;

    printf("\nIngrese el nombre de la categoria: ");
    leer_linea(nombre, sizeof(nombre));

    if (strlen(nombre) == 0) {
        printf("El nombre de la categoria no puede estar vacio.\n");
        return;
    }

    const char *sql = "INSERT INTO categorias(nombre) VALUES (?);";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al preparar la consulta: %s\n", sqlite3_errmsg(db));
        return;
    }

    sqlite3_bind_text(stmt, 1, nombre, -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);

    if (rc == SQLITE_DONE) {
        printf("Categoria creada correctamente.\n");
    } else {
        fprintf(stderr, "Error al crear categoria: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
}

void ver_categorias(sqlite3 *db) {
    sqlite3_stmt *stmt;

    const char *sql = "SELECT id, nombre FROM categorias ORDER BY nombre ASC;";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al preparar la consulta: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\nCATEGORIAS REGISTRADAS\n");
    printf("----------------------\n");

    int hay_datos = 0;

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *nombre = sqlite3_column_text(stmt, 1);

        printf("%d. %s\n", id, nombre);
        hay_datos = 1;
    }

    if (!hay_datos) {
        printf("No hay categorias registradas.\n");
    }

    sqlite3_finalize(stmt);
}
