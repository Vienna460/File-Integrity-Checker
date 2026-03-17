# File-Integrity-Checker
A lightweight command-line tool written in C for verifying file integrity using SHA-256 hashing.  This project demonstrates low-level file handling, cryptographic hashing, and secure coding practices using modern APIs from OpenSSL.

# Feature
* Generate SHA-256 hash of a file
* Save hash as baseline
* Verify file integrity against saved hash
* Uses modern OpenSSL EVP API (OpenSSL 3+)
* Efficient buffered file reading (4096 bytes)

# Requirements
1. GCC Compiler
2. OpenSSL (libcrypto)

# Usage
1. Generate hash
   ./checker hash file.txt
2. Save hash (baseline)
   ./checker save file.txt baseline.hash
3. Verify hash
   ./checker verify file.txt baseline.hash
