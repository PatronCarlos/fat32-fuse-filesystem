# Sistema de Archivos FAT32 con FUSE

🇬🇧 English version: [README.md](README.md)

## Descripción General

Este proyecto implementa un sistema de archivos FAT32 en espacio de usuario utilizando el framework FUSE (Filesystem in Userspace).

El sistema permite montar imágenes de disco FAT32, construir una representación en memoria de la estructura de directorios y proporcionar soporte para operaciones de archivos y directorios mediante las interfaces estándar de sistemas de archivos.

Desarrollado como parte de la materia Sistemas Operativos en la Facultad de Matemática, Astronomía, Física y Computación (FaMAF), Universidad Nacional de Córdoba (UNC).

---

## Características

* Soporte para sistemas de archivos FAT32
* Implementación de un sistema de archivos en espacio de usuario mediante FUSE
* Gestión de archivos y directorios
* Administración de la tabla FAT (File Allocation Table)
* Operaciones de lectura y escritura
* Abstracción de la estructura jerárquica de directorios
* Montaje de imágenes de disco
* Mantenimiento de la consistencia del sistema de archivos
* Conjunto de pruebas funcionales

---

## Arquitectura

El sistema de archivos está organizado en varios módulos:

### fat_fuse.c

Punto de entrada principal del sistema. Inicializa el volumen FAT y monta el sistema de archivos mediante FUSE.

### fat_volume.c

Carga e interpreta los metadatos de FAT32, incluyendo:

* BIOS Parameter Block (BPB)
* Sector de arranque (Boot Sector)
* Tablas FAT
* Estructura del directorio raíz

### fat_fuse_ops.c

Implementa las operaciones del sistema de archivos requeridas por FUSE.

### fat_fs_tree.c

Proporciona una representación abstracta de la jerarquía de directorios utilizando estructuras de datos basadas en árboles, optimizadas para búsquedas y recorridos eficientes.

### fat_file.c

Gestiona los metadatos de los archivos y las operaciones relacionadas con ellos.

### fat_table.c

Implementa la administración de la tabla FAT, la asignación de clústeres y el recorrido de cadenas de clústeres.

---

## Tecnologías

* C
* FUSE
* FAT32
* Linux
* GLib
* Check
* Sistemas Operativos

---

## Compilación

### Dependencias

Ubuntu / Debian:

```bash
sudo apt install libfuse-dev libglib2.0-dev check
```

### Compilar

```bash
make
```

### Ejecutar

```bash
mkdir mnt
./fat-fuse path/to/image.img ./mnt
```

### Desmontar

```bash
fusermount -u ./mnt
```

---

## Pruebas

Ejecutar pruebas de estructuras de datos:

```bash
make test-ht
make test-ft
```

Ejecutar pruebas funcionales del sistema de archivos:

```bash
bash tests/test_fs.sh <punto_de_montaje> <imagen>
```

Ejecutar pruebas del sistema de registro:

```bash
bash tests/test_logging.sh <punto_de_montaje> <imagen>
```

---

## Contexto Académico

Facultad de Matemática, Astronomía, Física y Computación (FaMAF)

Universidad Nacional de Córdoba (UNC)

Sistemas Operativos – 2024
