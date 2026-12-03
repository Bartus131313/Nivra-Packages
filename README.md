# Nivra Packages

Static native Nivra OS package repository. Publish the exact catalog and
declared files together, with LF line endings.

- index.txt: NIVRA-PKG-2 manifest (name, version, ELF size/hash, manual size/hash).
- index.sha256: checksum of the exact manifest bytes.
- pkghello-1.0.elf: native i386 demonstration executable.
- pkghello-1.0.1: its plain-text section 1 manual.

## Install

In Nivra, run:

    sudo pkg source https://github.com/Bartus131313/Nivra-Packages
    pkg list --available
    sudo pkg install pkghello
    pkghello
    man pkghello
    pkg list

Verified HTTPS automatically calculates and pins the catalog digest.
Use sudo pkg update auto to explicitly accept a new HTTPS catalog.
Plain HTTP mirrors still require an independently trusted SHA-256.
Packages are native Nivra ELF32/i386 executables, not Linux binaries.

## Add a package

From the OS project, provide both the executable and a manual:

    python3 scripts/package_repo.py build --output ../Nivra-Packages --merge --package NAME VERSION PATH_TO_ELF --manual NAME PATH_TO_MANUAL

Start the manual directly with NAME; the viewer generates the title and colors.
The manual must be ASCII, at most 1023 bytes, with NAME (four-space
indented NAME - summary), SYNOPSIS, DESCRIPTION and SEE ALSO sections.
Both hashes are verified before installation. The manual is installed
in /var/pkg/man/man1/NAME.1. Legacy v1 catalogs remain readable.
