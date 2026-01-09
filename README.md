*Este proyecto ha sido creado como parte del currículo de 42 por jabad-di.*

# get_next_line

## Descripción

El proyecto **get_next_line** consiste en implementar una función en lenguaje C capaz de leer un archivo línea por línea a partir de un *file descriptor* (`fd`). Cada llamada a la función devuelve la siguiente línea disponible, incluyendo el carácter de salto de línea (`\n`) si existe, o `NULL` cuando se alcanza el final del archivo o se produce un error.

El objetivo principal del proyecto es comprender y aplicar conceptos clave como:

* Gestión de memoria dinámica
* Uso de variables estáticas
* Lectura con la función `read()`
* Manejo eficiente de buffers

---

## Instrucciones

### Compilación

El proyecto se compila junto con el archivo que lo utilice. Ejemplo:

```bash
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Donde:

* `BUFFER_SIZE` define el tamaño del buffer de lectura.
* `main.c` es un archivo de prueba (no incluido, se tiene que crear el archivo).

### Ejemplo main.c

```c
#include <fcntl.h>
#include <stdio.h> 
#include <unistd.h>
#include <stdlib.h>  
#include "get_next_line.h"

int main(int argc, char **argv)
{
    int fd;
    char *line;

    if (argc != 2)
    {
        printf("Usa: %s <nombre_archivo>\n", argv[0]);
        return 1;
    }

    fd = open(argv[1], O_RDONLY);
    if (fd < 0)
    {
        perror("Error");
        return 1;
    }

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return 0;
}

```
## Ejecutar los files descriptors

una vez que ya tienes el archivo `a.out`, ejecutaremos el siguiente comando

```c
./a.out tu_archivo.txt
```
si tubieses los  `tu_archivos.txt` en una carpeta ejecutaremos el siguiente comando
```c
./a.out ./name_file/tu_archivo.txt
```
## Explicación del algoritmo

El algoritmo se basa en el uso de un **stash** (buffer estático) que conserva la información leída entre llamadas a la función.

### Flujo general:

1. Se inicializa el *stash* si aún no existe.
2. Se leen bloques de tamaño `BUFFER_SIZE` desde el `fd`.
3. Cada bloque leído se concatena al *stash*.
4. La lectura continúa hasta encontrar un salto de línea (`\n`) o llegar al final del archivo.
5. Se extrae la línea completa desde el *stash*.
6. El contenido restante se conserva para la siguiente llamada.

### El concepto del codigo

Este enfoque permite:

* Evitar lecturas innecesarias.
* Mantener el estado entre llamadas sin variables globales.
* Cumplir con el comportamiento esperado de la función incluso con líneas muy largas o buffers pequeños.

---

## Parte bonus (múltiples file descriptors)

### Compilación

El proyecto se compila junto con el archivo que lo utilice. Ejemplo:

```bash
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

Donde:

* `BUFFER_SIZE` define el tamaño del buffer de lectura.
* `main.c` es un archivo de prueba (no incluido, se tiene que crear el archivo).

### Ejemplo main.c

```c
int main(void)
{
    int     fd1;
    int     fd2;
    char    *line;
	int		reference;

    fd1 = open("tu_archivo.txt", O_RDONLY);
    fd2 = open("tu_archivo.txt", O_RDONLY);
	if (fd1 < 0 || fd2 < 0)
	{
		printf("error de archivo\n");
		return (1);
	}
    reference = 1;
	while (reference)
	{
		reference = 0;
		if (line = get_next_line(fd1))
		{
			printf("Archivo1: %s", line);
			free(line);
			reference = 1;
		}
		if (line = get_next_line(fd2))
		{
			printf("Archivo2: %s", line);
			free(line);
			reference = 1;
		}
	}
    close(fd1);
    close(fd2);
    return (0);
}
```
## Ejecutar los files descriptors

una vez que ya tienes el archivo `a.out`, ejecutaremos el siguiente comando

```c
./a.out
```
para cambiar de `tus_archivos.txt` tienes que modificar directamente en el main
en esta parte

```c
fd1 = open("tu_archivo.txt", O_RDONLY);
fd2 = open("tu_archivo.txt", O_RDONLY);
```
---

## Manejo de errores

El programa devuelve `NULL` en los siguientes casos:

* `fd` inválido
* `BUFFER_SIZE <= 0`
* Error en la llamada a `read()`
* Fallo en la asignación de memoria

En todos los casos se libera la memoria correspondiente para evitar *memory leaks*.

---

## Recursos

### Referencias

* Manual de `read()` y `open()` (man pages)
* Documentación oficial del lenguaje C
* Norminette de 42
* Subject oficial de **get_next_line**

### Uso de Inteligencia Artificial

Se ha utilizado IA como herramienta de apoyo para:

* Mejorar la claridad de la documentación (README).
* para debatir dudas de seudocodigo respecto al algoritmo del proyecto.

La lógica, implementación y decisiones técnicas del código han sido desarrolladas y comprendidas por el autor del proyecto.
