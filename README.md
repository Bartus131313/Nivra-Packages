# Nivra Packages

Native ELF32/i386 utilities for Nivra OS 0.3.6 and later, with verified
manuals and shared command help. These are native Nivra executables, not
Linux binaries.

| Package | Version | Purpose |
| --- | --- | --- |
| nl | 1.0 | Number every input line |
| rev | 1.0 | Reverse lines by UTF-8 scalar |
| cut | 1.0 | Extract one delimited field |
| crc32sum | 1.0 | Calculate IEEE CRC-32 (not cryptographic) |

## Install

Inside Nivra, after the catalog has been published to GitHub:

    sudo pkg source https://raw.githubusercontent.com/Bartus131313/Nivra-Packages/main/index.txt
    sudo pkg update auto
    pkg list --available
    sudo pkg install nl
    sudo pkg install rev
    sudo pkg install cut
    sudo pkg install crc32sum

## Examples

    echo hello | nl
    echo hello | rev
    echo a:b:c | cut -d : -f 2
    printf 123456789 | crc32sum
    man cut
    cut --help

The CRC example returns cbf43926. The original demonstration package
pkghello is retired from this catalog; existing installations are not
automatically removed.

## Build from source

The src/ directory contains each native C program, shared stream helper,
and section 1 manual. With the Nivra OS source checkout beside this
repository, run from the OS checkout (WSL/Linux):

    make TOOLCHAIN=system package-extras

This compiles against the OS runtime and writes the four-package catalog
and payloads into this repository. For a separate staging directory,
supply PACKAGE_REPO=PATH. The target rebuilds this catalog, rather than
merging unknown packages. Do not mix Linux ELFs with native Nivra ELFs.

## Verification

index.txt is the NIVRA-PKG-2 manifest containing ELF and manual sizes
and SHA-256 hashes. index.sha256 pins the exact catalog bytes. The OS
validates each artifact before installing it. Direct verified HTTPS
can calculate a new catalog pin; HTTP requires an independently trusted
digest. SHA-256 pins are not package signatures.

Every package supports --help on Nivra 0.3.6 and later. Manuals are ASCII
and are installed under /var/pkg/man/man1/. Build and test using the
matching Nivra runtime; the OS test_help_packages.py suite installs,
exercises and removes each package on disposable storage.
