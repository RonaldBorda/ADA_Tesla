# Proyecto FTXUI — Instalación y Ejecución

Este proyecto utiliza FTXUI, una librería moderna para interfaces en terminal.

## Requisitos previos

### Linux (Ubuntu/Debian)
```bash
sudo apt install g++ cmake git -y
```

### macOS
```bash
brew install cmake git
```

### Windows (MSYS2)
1. Instalar MSYS2 desde https://www.msys2.org
2. Abrir **MSYS2 MinGW64**
3. Ejecutar:
```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake git
```

## Compilar el proyecto
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Ejecutar la aplicación

### Linux / macOS
```bash
./app
```

### Windows (MSYS2)
```bash
./app.exe
```

## Nota
El archivo `CMakeLists.txt` ya incluye `FetchContent`, por lo que FTXUI se descargará automáticamente durante la compilación.
