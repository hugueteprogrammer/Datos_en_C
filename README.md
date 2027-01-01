# Estructuras de Datos en C

Colección de proyectos en C enfocados en el diseño e implementación de Tipos Abstractos de Datos (TADs) —listas estáticas, listas dinámicas, listas ordenadas y pilas— aplicados a un sistema de gestión de subastas de consolas, con validación mediante scripts de pruebas unitarias y funcionales.

## Estructura del repositorio

| Carpeta | Contenido | Estructuras de datos |
| :--- | :--- | :--- |
| **`00-tad-racional/`** | Implementación del TAD `Racional`. | Versión mediante `struct` y versión con punteros y memoria dinámica. |
| **`01-listas-no-ordenadas/`** | Gestión básica de consolas y pujas (comandos `N`, `D`, `B`, `S`). | Lista estática y lista dinámica (no ordenadas). |
| **`02-lista-dinamica-pila/`** | Ampliación del sistema de subastas (`A`, `I`, `R`, estadísticas de *top bid*). | Lista dinámica ordenada (`console_list`) + pila estática (`bid_stack`). |
| **`03-listas-ordenadas/`** | Gestión de consolas y pujas con listas ordenadas (`N`, `D`, `B`, `S`). | Lista estática ordenada y lista dinámica ordenada. |
| **`04-lista-estatica-pila/`** | Sistema completo de subastas con retirada de pujas (`W` — `withdrawAll`). | Lista estática ordenada (`console_list`) + pila estática (`bid_stack`). |

## Requisitos

* `gcc` (probado con `-Wall -Wextra`)
* `bash` (para ejecutar los scripts de verificación)
* `valgrind` *(opcional, para comprobación de memoria dinámica)*

## Compilación y pruebas

### 00-tad-racional
Desde la carpeta `00-tad-racional/`, elige la implementación en `main.c` (`racional_struct.h` o `racional_pointer.h`) y compila:

```bash
cd P0
gcc -Wall -Wextra main.c racional_pointer.c -o racional
./racional
```

### 01 a 04
Cada carpeta (`01-listas-no-ordenadas/` a `04-lista-estatica-pila/`) incluye su propio `script.sh` que compila con `-Wall -Wextra`, ejecuta los casos de prueba y compara la salida con los ficheros de referencia:

```bash
cd 01-listas-no-ordenadas/   # o 02, 03, 04
./script.sh -p test -v   # Tests unitarios de los TADs
./script.sh -p main -v   # Tests funcionales del programa principal
```

## Autores

* **Hugo Fernández Hernández** — [hugueteprogrammer](https://github.com/hugueteprogrammer)
* **Víctor Devesa Fernández** — [DevesaV](https://github.com/DevesaV)