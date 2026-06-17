#include <ctype.h>
#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DB_PATH "data/finanzas.db"
#define MAX_INPUT 100

void mostrar_menu(void);
void limpiar_buffer(void);
void leer_linea(char *buffer, size_t size);

int es_bisiesto(int anio);
int validar_fecha(const char *fecha);

int inicializar_base_datos(sqlite3 *db);

void crear_categoria(sqlite3 *db);
void ver_categorias(sqlite3 *db);
void registrar_ingreso(sqlite3 *db);
int categoria_existe(sqlite3 *db, int categoria_id);
void registrar_gasto(sqlite3 *db);
void ver_movimientos(sqlite3 *db);
void ver_saldo_actual(sqlite3 *db);
void ver_gastos_por_categoria(sqlite3 *db);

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
            registrar_ingreso(db);
            break;

        case 4:
            registrar_gasto(db);
            break;

        case 5:
            ver_movimientos(db);
            break;

        case 6:
            ver_saldo_actual(db);
            break;

        case 7:
            ver_gastos_por_categoria(db);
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

int es_bisiesto(int anio) {
    if ((anio % 400) == 0) {
        return 1;
    }

    if ((anio % 100) == 0) {
        return 0;
    }

    if ((anio % 4) == 0) {
        return 1;
    }

    return 0;
}

int validar_fecha(const char *fecha) {
    int anio;
    int mes;
    int dia;
    int dias_por_mes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (strlen(fecha) != 10) {
        return 0;
    }

    if (fecha[4] != '-' || fecha[7] != '-') {
        return 0;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }

        if (!isdigit((unsigned char)fecha[i])) {
            return 0;
        }
    }

    if (sscanf(fecha, "%4d-%2d-%2d", &anio, &mes, &dia) != 3) {
        return 0;
    }

    if (anio < 1900 || anio > 2100) {
        return 0;
    }

    if (mes < 1 || mes > 12) {
        return 0;
    }

    if (es_bisiesto(anio)) {
        dias_por_mes[1] = 29;
    }

    if (dia < 1 || dia > dias_por_mes[mes - 1]) {
        return 0;
    }

    return 1;
}

int inicializar_base_datos(sqlite3 *db) {
    char *err_msg = NULL;

    const char *sql_categorias = "CREATE TABLE IF NOT EXISTS categorias ("
                                 "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                 "nombre TEXT NOT NULL UNIQUE"
                                 ");";

    const char *sql_movimientos = "CREATE TABLE IF NOT EXISTS movimientos ("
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

    printf("\nCREAR CATEGORIA\n");
    printf("----------------\n");

    printf("Ingrese el nombre de la categoria: ");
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
    } else if (rc == SQLITE_CONSTRAINT) {
        printf("No se pudo crear la categoria. Ya existe una categoria con ese nombre.\n");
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

        printf("%d. %s\n", id, (const char *)nombre);
        hay_datos = 1;
    }

    if (!hay_datos) {
        printf("No hay categorias registradas.\n");
    }

    sqlite3_finalize(stmt);
}

void registrar_ingreso(sqlite3 *db) {
    char fecha[MAX_INPUT];
    char descripcion[MAX_INPUT];
    double monto;
    sqlite3_stmt *stmt;

    printf("\nREGISTRAR INGRESO\n");
    printf("-----------------\n");

    printf("Ingrese la fecha (YYYY-MM-DD): ");
    leer_linea(fecha, sizeof(fecha));

    if (!validar_fecha(fecha)) {
        printf("Fecha invalida. Use el formato YYYY-MM-DD y una fecha real.\n");
        return;
    }

    printf("Ingrese una descripcion: ");
    leer_linea(descripcion, sizeof(descripcion));

    if (strlen(descripcion) == 0) {
        printf("La descripcion no puede estar vacia.\n");
        return;
    }

    printf("Ingrese el monto del ingreso: ");

    if (scanf("%lf", &monto) != 1) {
        printf("Monto invalido.\n");
        limpiar_buffer();
        return;
    }

    limpiar_buffer();

    if (monto <= 0) {
        printf("El monto debe ser mayor que cero.\n");
        return;
    }

    const char *sql = "INSERT INTO movimientos(tipo, fecha, categoria_id, descripcion, monto) "
                      "VALUES ('ingreso', ?, NULL, ?, ?);";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al preparar la consulta: %s\n", sqlite3_errmsg(db));
        return;
    }

    sqlite3_bind_text(stmt, 1, fecha, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, descripcion, -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 3, monto);

    rc = sqlite3_step(stmt);

    if (rc == SQLITE_DONE) {
        printf("Ingreso registrado correctamente.\n");
    } else {
        fprintf(stderr, "Error al registrar ingreso: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
}

int categoria_existe(sqlite3 *db, int categoria_id) {
    sqlite3_stmt *stmt;
    int existe = 0;

    const char *sql = "SELECT COUNT(*) FROM categorias WHERE id = ?;";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al preparar la consulta: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    sqlite3_bind_int(stmt, 1, categoria_id);

    rc = sqlite3_step(stmt);

    if (rc == SQLITE_ROW) {
        existe = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);

    return existe > 0;
}

void registrar_gasto(sqlite3 *db) {
    char fecha[MAX_INPUT];
    char descripcion[MAX_INPUT];
    int categoria_id;
    double monto;
    sqlite3_stmt *stmt;

    printf("\nREGISTRAR GASTO\n");
    printf("----------------\n");

    printf("\nCategorias disponibles:\n");
    ver_categorias(db);

    printf("\nIngrese el ID de la categoria: ");

    if (scanf("%d", &categoria_id) != 1) {
        printf("ID de categoria invalido.\n");
        limpiar_buffer();
        return;
    }

    limpiar_buffer();

    if (!categoria_existe(db, categoria_id)) {
        printf("La categoria seleccionada no existe. Cree la categoria primero.\n");
        return;
    }

    printf("Ingrese la fecha (YYYY-MM-DD): ");
    leer_linea(fecha, sizeof(fecha));

    if (!validar_fecha(fecha)) {
        printf("Fecha invalida. Use el formato YYYY-MM-DD y una fecha real.\n");
        return;
    }

    printf("Ingrese una descripcion: ");
    leer_linea(descripcion, sizeof(descripcion));

    if (strlen(descripcion) == 0) {
        printf("La descripcion no puede estar vacia.\n");
        return;
    }

    printf("Ingrese el monto del gasto: ");

    if (scanf("%lf", &monto) != 1) {
        printf("Monto invalido.\n");
        limpiar_buffer();
        return;
    }

    limpiar_buffer();

    if (monto <= 0) {
        printf("El monto debe ser mayor que cero.\n");
        return;
    }

    const char *sql = "INSERT INTO movimientos(tipo, fecha, categoria_id, descripcion, monto) "
                      "VALUES ('gasto', ?, ?, ?, ?);";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al preparar la consulta: %s\n", sqlite3_errmsg(db));
        return;
    }

    sqlite3_bind_text(stmt, 1, fecha, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, categoria_id);
    sqlite3_bind_text(stmt, 3, descripcion, -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, monto);

    rc = sqlite3_step(stmt);

    if (rc == SQLITE_DONE) {
        printf("Gasto registrado correctamente.\n");
    } else {
        fprintf(stderr, "Error al registrar gasto: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
}

void ver_movimientos(sqlite3 *db) {
    sqlite3_stmt *stmt;

    const char *sql = "SELECT "
                      "m.id, "
                      "m.tipo, "
                      "m.fecha, "
                      "COALESCE(c.nombre, 'Sin categoria') AS categoria, "
                      "m.descripcion, "
                      "m.monto "
                      "FROM movimientos m "
                      "LEFT JOIN categorias c ON m.categoria_id = c.id "
                      "ORDER BY m.fecha ASC, m.id ASC;";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al preparar la consulta: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\nMOVIMIENTOS REGISTRADOS\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("%-5s %-10s %-12s %-18s %-25s %12s\n", "ID", "Tipo", "Fecha", "Categoria", "Descripcion",
           "Monto");
    printf("--------------------------------------------------------------------------------\n");

    int hay_datos = 0;

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *tipo = sqlite3_column_text(stmt, 1);
        const unsigned char *fecha = sqlite3_column_text(stmt, 2);
        const unsigned char *categoria = sqlite3_column_text(stmt, 3);
        const unsigned char *descripcion = sqlite3_column_text(stmt, 4);
        double monto = sqlite3_column_double(stmt, 5);

        printf("%-5d %-10s %-12s %-18s %-25s %12.2f\n", id, (const char *)tipo, (const char *)fecha,
               (const char *)categoria, (const char *)descripcion, monto);

        hay_datos = 1;
    }

    if (!hay_datos) {
        printf("No hay movimientos registrados.\n");
    }

    printf("--------------------------------------------------------------------------------\n");

    sqlite3_finalize(stmt);
}

void ver_saldo_actual(sqlite3 *db) {
    sqlite3_stmt *stmt;

    const char *sql =
        "SELECT "
        "COALESCE(SUM(CASE WHEN tipo = 'ingreso' THEN monto ELSE 0 END), 0) AS total_ingresos, "
        "COALESCE(SUM(CASE WHEN tipo = 'gasto' THEN monto ELSE 0 END), 0) AS total_gastos, "
        "COALESCE(SUM(CASE "
        "WHEN tipo = 'ingreso' THEN monto "
        "WHEN tipo = 'gasto' THEN -monto "
        "ELSE 0 END), 0) AS saldo "
        "FROM movimientos;";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al preparar la consulta: %s\n", sqlite3_errmsg(db));
        return;
    }

    rc = sqlite3_step(stmt);

    if (rc == SQLITE_ROW) {
        double total_ingresos = sqlite3_column_double(stmt, 0);
        double total_gastos = sqlite3_column_double(stmt, 1);
        double saldo = sqlite3_column_double(stmt, 2);

        printf("\nSALDO ACTUAL\n");
        printf("-----------------------------\n");
        printf("Total de ingresos: %12.2f\n", total_ingresos);
        printf("Total de gastos:   %12.2f\n", total_gastos);
        printf("-----------------------------\n");
        printf("Saldo actual:      %12.2f\n", saldo);
        printf("-----------------------------\n");

        if (saldo > 0) {
            printf("Estado: saldo positivo.\n");
        } else if (saldo < 0) {
            printf("Estado: saldo negativo. Los gastos superan los ingresos registrados.\n");
        } else {
            printf("Estado: saldo en cero.\n");
        }
    } else {
        printf("No se pudo calcular el saldo actual.\n");
    }

    sqlite3_finalize(stmt);
}

void ver_gastos_por_categoria(sqlite3 *db) {
    sqlite3_stmt *stmt;

    const char *sql = "SELECT "
                      "c.nombre AS categoria, "
                      "COUNT(m.id) AS cantidad_gastos, "
                      "SUM(m.monto) AS total_gastado "
                      "FROM movimientos m "
                      "INNER JOIN categorias c ON m.categoria_id = c.id "
                      "WHERE m.tipo = 'gasto' "
                      "GROUP BY c.id, c.nombre "
                      "ORDER BY total_gastado DESC;";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error al preparar la consulta: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\nGASTOS POR CATEGORIA\n");
    printf("--------------------------------------------------\n");
    printf("%-20s %-10s %15s\n", "Categoria", "Cantidad", "Total gastado");
    printf("--------------------------------------------------\n");

    int hay_datos = 0;
    char categoria_mayor[MAX_INPUT] = "";
    double mayor_gasto = 0.0;

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        const unsigned char *categoria = sqlite3_column_text(stmt, 0);
        int cantidad = sqlite3_column_int(stmt, 1);
        double total = sqlite3_column_double(stmt, 2);

        printf("%-20s %-10d %15.2f\n", (const char *)categoria, cantidad, total);

        if (!hay_datos) {
            strncpy(categoria_mayor, (const char *)categoria, sizeof(categoria_mayor) - 1);
            categoria_mayor[sizeof(categoria_mayor) - 1] = '\0';
            mayor_gasto = total;
        }

        hay_datos = 1;
    }

    if (!hay_datos) {
        printf("No hay gastos registrados.\n");
    } else {
        printf("--------------------------------------------------\n");
        printf("Categoria con mayor gasto: %s\n", categoria_mayor);
        printf("Monto total en esa categoria: %.2f\n", mayor_gasto);
    }

    sqlite3_finalize(stmt);
}
