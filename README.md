# FAT32 FUSE Filesystem

🇪🇸 Spanish version: [README_ES.md](README_ES.md)

## Overview

This project implements a FAT32 filesystem in user space using the FUSE (Filesystem in Userspace) framework.

The filesystem mounts FAT32 disk images, builds an in-memory representation of the directory tree, and provides support for file and directory operations through standard filesystem interfaces.

Developed as part of the Operating Systems course at FaMAF (Faculty of Mathematics, Astronomy, Physics and Computing), National University of Córdoba (UNC).

---

## Features

* FAT32 filesystem support
* FUSE-based userspace filesystem
* File and directory management
* FAT table handling
* Read and write operations
* Directory tree abstraction
* Disk image mounting
* Filesystem consistency management
* Functional test suite

---

## Architecture

The filesystem is organized into several modules:

### fat_fuse.c

Entry point of the filesystem. Initializes the FAT volume and mounts the filesystem through FUSE.

### fat_volume.c

Loads and parses FAT32 metadata, including:

* BIOS Parameter Block (BPB)
* Boot sector
* FAT tables
* Root directory structure

### fat_fuse_ops.c

Implements the filesystem operations required by FUSE.

### fat_fs_tree.c

Provides an abstract representation of the directory hierarchy using tree-based data structures optimized for lookup and traversal.

### fat_file.c

Handles file metadata and file-related operations.

### fat_table.c

Implements FAT table management, cluster allocation and cluster chain traversal.

---

## Technologies

* C
* FUSE
* FAT32
* Linux
* GLib
* Check
* Operating Systems

---

## Building

### Dependencies

Ubuntu / Debian:

```bash
sudo apt install libfuse-dev libglib2.0-dev check
```

### Compile

```bash
make
```

### Run

```bash
mkdir mnt
./fat-fuse path/to/image.img ./mnt
```

### Unmount

```bash
fusermount -u ./mnt
```

---

## Testing

Run data structure tests:

```bash
make test-ht
make test-ft
```

Run filesystem tests:

```bash
bash tests/test_fs.sh <mountpoint> <image>
```

Run logging tests:

```bash
bash tests/test_logging.sh <mountpoint> <image>
```

---

## Academic Context

Faculty of Mathematics, Astronomy, Physics and Computing (FaMAF)

National University of Córdoba (UNC)

Operating Systems Course – 2024
