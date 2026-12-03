# Nivra Packages

Static package repository for Nivra OS. No dedicated public server is required.

- `index.txt`: machine-readable manifest (NIVRA-PKG-1).
- `index.sha256`: checksum of the exact manifest bytes.
- `pkghello-1.0.elf`: independently installable demonstration package.

Each manifest record contains name, version, byte size, and SHA-256 digest.
Payloads are native Nivra i386 ELF executables, not Linux binaries. Preserve
LF line endings; changing manifest bytes changes the trusted digest.

## Using the repository

Publish these files to the root of a public GitHub repository. In the Nivra
OS project, run `make package-relay` on the host (same WSL environment as QEMU).
In Nivra run `pkg` or `pkg source`, enter your GitHub repository URL, the
trusted digest from index.sha256, and the relay URL (Enter accepts the QEMU
host default). The default branch is main; use a URL ending in /tree/BRANCH
to select a different simple branch or commit.

Then run `pkg search`, `pkg install pkghello` and `pkghello`.

To change the repository use `pkg source URL SHA256`. For an updated manifest,
use `pkg update NEW_SHA256`. Obtain digests through a trusted channel.
The host relay uses HTTPS; Nivra currently uses HTTP to the local relay and
independently verifies the manifest and package hashes.

## Adding packages

Build a native executable with the Nivra SDK, then from the OS project run:

    python3 scripts/package_repo.py build --output ../Nivra-Packages --merge \
        --package NAME VERSION PATH_TO_ELF

This updates the manifest and retains existing entries. Publish the changed
manifest, digest and package files together. No remote is configured here;
the repository owner chooses where to publish it.
