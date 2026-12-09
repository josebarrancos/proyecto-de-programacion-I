# Juego 4 en raya - Programación I

Juego desarrollado en C++ con una interfaz gráfica utilizando la librería raylib.

## Requisitos

Para ejecutar el juego en Windows necesitamos:

- MSYS2 UCRT64
- Compilador G++
- Librería gráfica raylib

## Instalación

Primero instalamos MSYS2 desde https://www.msys2.org/

Después abrimos MSYS2 UCRT64 y ejecutamos:

```bash
pacman -Syu
```

Luego instalamos el compilador y raylib:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
```

## Cómo ejecutar el juego

1. Descargar y descomprimir el proyecto
2. Abrir la carpeta del juego
3. Ejecutar `JUGAR.bat`
4. Se compilará el código y se abrirá el juego

El archivo `JUGAR.bat` utiliza la instalación de MSYS2 ubicada en `C:\msys64`.

## Funciones del juego

- Tablero de 6 filas y 7 columnas
- Dos jugadores por turnos
- Detección de victorias y empates
- Contador de partidas ganadas
- Botón para reiniciar la partida

## Archivos principales

- `cuatro_en_raya.cpp` contiene el código del juego
- `JUGAR.bat` compila y ejecuta el programa
