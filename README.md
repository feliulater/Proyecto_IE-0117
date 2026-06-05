# Sistema de Gestión Financiera Personal en C

## Descripción del proyecto

Este proyecto consiste en una aplicación de línea de comandos escrita en lenguaje C para la gestión financiera personal. El sistema permitirá registrar ingresos, gastos y categorías, almacenando la información de forma persistente mediante una base de datos local SQLite.

## Biblioteca utilizada

La biblioteca open source principal del proyecto es SQLite, utilizada para crear y consultar una base de datos local sin necesidad de un servidor externo.

## Funcionalidades iniciales

En esta primera versión se incluye:

- Menú principal del sistema.
- Conexión con SQLite.
- Creación automática de las tablas principales.
- Estructura inicial para futuras funcionalidades de categorías, ingresos, gastos y reportes.

## Dependencias

Para compilar y ejecutar el proyecto se requiere:

- GCC
- Make
- SQLite3
- Librería de desarrollo de SQLite para C

En Ubuntu/Debian se pueden instalar con:

```bash
sudo apt update
sudo apt install build-essential sqlite3 libsqlite3-dev
