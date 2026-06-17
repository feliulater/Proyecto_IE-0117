# Sistema de Gestión Financiera Personal en C

## Descripción del proyecto

Este proyecto consiste en una aplicación de línea de comandos escrita en lenguaje C para la gestión financiera personal. El sistema permite registrar ingresos, gastos y categorías, almacenando la información de forma persistente mediante una base de datos local SQLite.

El objetivo principal del proyecto es integrar una biblioteca open source dentro de una aplicación desarrollada en C, aplicando buenas prácticas de programación, validación de entradas, documentación, uso de Git y automatización de compilación mediante Makefile.

## Biblioteca utilizada

La biblioteca open source principal utilizada es **SQLite**.

SQLite permite crear y consultar una base de datos local sin necesidad de configurar un servidor externo. En este proyecto se utiliza para almacenar categorías, ingresos y gastos de forma persistente, de modo que la información se conserva aunque el programa se cierre y se vuelva a ejecutar.

## Funcionalidades implementadas

El sistema permite:

* Crear categorías de gasto.
* Visualizar categorías registradas.
* Registrar ingresos.
* Registrar gastos asociados a una categoría.
* Consultar el historial de movimientos financieros.
* Calcular el saldo actual.
* Permitir saldo positivo, cero o negativo.
* Mostrar gastos agrupados por categoría.
* Identificar la categoría con mayor gasto.
* Validar fechas, montos y entradas del usuario.

## Dependencias

Para compilar y ejecutar el proyecto se requiere:

* GCC
* Make
* SQLite3
* Librería de desarrollo de SQLite para C

En sistemas basados en Ubuntu/Debian, las dependencias se pueden instalar con:

```bash
sudo apt update
sudo apt install build-essential sqlite3 libsqlite3-dev
```

Opcionalmente, para aplicar formato automático al código fuente:

```bash
sudo apt install clang-format
```

## Compilación

Desde la carpeta principal del proyecto, ejecutar:

```bash
make
```

Esto compila el archivo fuente principal y genera el ejecutable en la carpeta `build/`.

## Ejecución

Para ejecutar el programa:

```bash
./build/finanzas
```

También se puede compilar y ejecutar directamente con:

```bash
make run
```

## Limpieza de archivos generados

Para eliminar archivos compilados:

```bash
make clean
```

Esta regla elimina el ejecutable, archivos objeto y archivos de dependencias generados durante la compilación.

## Uso del programa

Al ejecutar el programa, se muestra un menú interactivo en terminal:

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

### Flujo de uso recomendado

Un flujo básico de prueba sería:

1. Crear una categoría, por ejemplo `Comida`.
2. Crear otra categoría, por ejemplo `Transporte`.
3. Registrar un ingreso con fecha, descripción y monto.
4. Registrar un gasto asociado a una categoría.
5. Consultar los movimientos registrados.
6. Ver el saldo actual.
7. Ver el reporte de gastos por categoría.

## Diseño de la base de datos

El sistema utiliza una base de datos local ubicada en:

```text
data/finanzas.db
```

Esta base de datos se crea automáticamente al ejecutar el programa si no existe previamente.

### Tabla `categorias`

La tabla `categorias` almacena las categorías de gasto creadas por el usuario.

Campos principales:

```text
id
nombre
```

El campo `id` es la llave primaria de la tabla. El campo `nombre` es único, por lo que no se permiten categorías repetidas.

### Tabla `movimientos`

La tabla `movimientos` almacena tanto ingresos como gastos.

Campos principales:

```text
id
tipo
fecha
categoria_id
descripcion
monto
```

El campo `tipo` puede tener dos valores:

```text
ingreso
gasto
```

Para los ingresos, `categoria_id` se almacena como `NULL`, ya que no pertenecen a una categoría de gasto. Para los gastos, `categoria_id` referencia una categoría existente en la tabla `categorias`.

## Validaciones implementadas

El programa incluye validaciones para reducir errores de entrada del usuario:

* La opción del menú debe ser numérica.
* Las fechas deben tener formato `YYYY-MM-DD`.
* Se validan fechas reales, evitando meses inválidos o días fuera de rango.
* Se consideran años bisiestos para validar febrero.
* Los montos deben ser mayores que cero.
* Las descripciones no pueden estar vacías.
* Las categorías no pueden estar vacías.
* No se permiten categorías duplicadas.
* Para registrar un gasto, la categoría seleccionada debe existir.

## Estructura del proyecto

```text
finanzas_c_repo/
├── src/
│   └── main.c
├── tests/
│   └── test_sqlite.c
├── include/
├── build/
│   └── .gitkeep
├── data/
│   └── .gitkeep
├── docs/
│   └── .gitkeep
│   └── diseno.md
├── Makefile
├── README.md
├── .gitignore
└── .clang-format
```

## Descripción de archivos principales

### `src/main.c`

Contiene la lógica principal del sistema, incluyendo:

* Menú principal.
* Conexión con SQLite.
* Creación automática de tablas.
* Registro de categorías.
* Registro de ingresos.
* Registro de gastos.
* Consulta de movimientos.
* Cálculo de saldo actual.
* Reporte de gastos por categoría.

### `src/test_sqlite.c`

Archivo de prueba utilizado durante la etapa inicial del proyecto para verificar que la biblioteca SQLite estaba correctamente instalada y podía utilizarse desde C.

### `Makefile`

Automatiza la compilación del proyecto. Incluye reglas para compilar, ejecutar y limpiar archivos generados.

### `.gitignore`

Evita subir al repositorio archivos generados localmente, como ejecutables, archivos objeto y la base de datos creada durante la ejecución.

### `.clang-format`

Define reglas de formato para mantener una indentación y estilo de código consistentes.

## Buenas prácticas aplicadas

Durante el desarrollo se aplicaron varias buenas prácticas de programación:

* Uso de nombres descriptivos en funciones y variables.
* Validación de entradas del usuario.
* Uso de constantes mediante `#define`.
* Uso de consultas preparadas de SQLite.
* Separación entre archivos fuente, archivos generados y datos locales.
* Compilación con banderas `-Wall` y `-Wextra`.
* Uso de Makefile para automatizar la construcción.
* Uso de `.gitignore` para evitar subir archivos generados.
* Uso de `.clang-format` para mantener formato consistente.

## Estado del proyecto

El núcleo funcional del sistema ya se encuentra implementado. El programa permite gestionar categorías, ingresos, gastos, movimientos, saldo actual y reportes por categoría desde una interfaz de terminal.

Como posibles mejoras futuras se podrían agregar:

* Exportación de reportes a archivos CSV o TXT.
* Filtros por fecha.
* Filtros por categoría.
* Visualización del saldo en el tiempo.
* Modularización del código en múltiples archivos `.c` y `.h`.

## Autor

Felipe Ulate Rodríguez

Universidad de Costa Rica
Programación Bajo Plataformas Abiertas
I Semestre 2026
