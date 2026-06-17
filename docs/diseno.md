# Diseño del proyecto

## Descripción general

El proyecto consiste en una aplicación de línea de comandos escrita en lenguaje C para la gestión financiera personal. El sistema permite registrar categorías, ingresos y gastos, además de consultar movimientos, calcular el saldo actual y generar reportes básicos por categoría.

La información se almacena de forma persistente mediante SQLite, una biblioteca open source que permite utilizar una base de datos local sin necesidad de configurar un servidor externo.

## Flujo general del programa

El programa inicia en la función `main()`. El flujo principal es el siguiente:

1. Se abre la base de datos local ubicada en `data/finanzas.db`.
2. Se crean las tablas necesarias si no existen.
3. Se muestra un menú interactivo en terminal.
4. El usuario selecciona una opción.
5. Según la opción seleccionada, se llama a la función correspondiente.
6. Al salir, se cierra la conexión con la base de datos.

## Menú principal

El sistema presenta el siguiente menú:

```text
=====================================
 SISTEMA DE GESTION FINANCIERA
=====================================
1. Crear categoria
2. Ver categorias
3. Registrar ingreso
4. Registrar gasto
5. Ver movimientos
6. Ver saldo actual
7. Ver gastos por categoria
8. Salir
=====================================
Seleccione una opcion:
```

## Diseño de la base de datos

El sistema utiliza dos tablas principales: `categorias` y `movimientos`.

### Tabla `categorias`

Esta tabla almacena las categorías de gasto creadas por el usuario.

Campos:

* `id`: identificador único de la categoría.
* `nombre`: nombre de la categoría.

El campo `nombre` tiene una restricción `UNIQUE`, por lo que no se permiten categorías repetidas.

### Tabla `movimientos`

Esta tabla almacena tanto ingresos como gastos.

Campos:

* `id`: identificador único del movimiento.
* `tipo`: indica si el movimiento es `ingreso` o `gasto`.
* `fecha`: fecha del movimiento en formato `YYYY-MM-DD`.
* `categoria_id`: referencia a una categoría, en caso de ser un gasto.
* `descripcion`: descripción del movimiento.
* `monto`: monto del ingreso o gasto.

Para los ingresos, `categoria_id` se almacena como `NULL`, ya que no pertenecen a una categoría de gasto. Para los gastos, `categoria_id` debe corresponder a una categoría existente.

## Funciones principales

### `inicializar_base_datos`

Crea las tablas `categorias` y `movimientos` si todavía no existen.

### `crear_categoria`

Solicita al usuario el nombre de una categoría y lo guarda en la base de datos.

### `ver_categorias`

Consulta y muestra todas las categorías registradas.

### `registrar_ingreso`

Registra un ingreso con fecha, descripción y monto. Los ingresos se almacenan con `tipo = ingreso` y `categoria_id = NULL`.

### `registrar_gasto`

Registra un gasto asociado a una categoría existente. Antes de guardar el gasto, valida que la categoría seleccionada exista.

### `ver_movimientos`

Muestra todos los movimientos registrados, incluyendo ingresos y gastos.

### `ver_saldo_actual`

Calcula el saldo actual del usuario mediante la diferencia entre ingresos y gastos.

### `ver_gastos_por_categoria`

Agrupa los gastos por categoría, calcula el total gastado en cada una e identifica la categoría con mayor gasto.

## Validaciones implementadas

El sistema incluye las siguientes validaciones:

* La opción del menú debe ser numérica.
* Las fechas deben tener formato `YYYY-MM-DD`.
* Se validan días, meses y años reales.
* Se consideran años bisiestos.
* Los montos deben ser mayores que cero.
* Las descripciones no pueden estar vacías.
* Las categorías no pueden estar vacías.
* No se permiten categorías repetidas.
* Para registrar un gasto, la categoría debe existir.

## Uso de SQLite

SQLite se utiliza mediante la biblioteca `sqlite3.h`.

Algunas funciones utilizadas son:

* `sqlite3_open`
* `sqlite3_exec`
* `sqlite3_prepare_v2`
* `sqlite3_bind_text`
* `sqlite3_bind_int`
* `sqlite3_bind_double`
* `sqlite3_step`
* `sqlite3_finalize`
* `sqlite3_close`

Se utilizan consultas preparadas para insertar y consultar información, lo cual permite una interacción más segura y ordenada con la base de datos.

## Posibles mejoras futuras

Algunas mejoras posibles son:

* Exportar reportes a archivos CSV o TXT.
* Agregar filtros por fecha.
* Agregar filtros por categoría.
* Mostrar una visualización del saldo en el tiempo.
* Modularizar el código en varios archivos `.c` y `.h`.
