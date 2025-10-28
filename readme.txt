Project 2B – S-DES CBC Hash Function
------------------------------------
Author: Rashil Shibakoti
Course: CSC 487 - Network Security
Instructor: Dr. Fourney

Description:
This program implements a CBC-based hash function using the Simplified DES (S-DES)
cipher. The hash is computed as follows:

  H0 = 0x00 (Initialization Vector)
  For each plaintext byte Xi:
      Hi = E_K(Xi XOR Hi-1)
  Final hash = Hn

Files:
  - proj2B_cbc_hash.c : Driver for CBC hash
  - proj1B_sdes.c/.h  : S-DES implementation
  - Makefile           : Build automation
  - plaintext.txt      : Input file
  - key.txt            : Optional 10-bit key file

Compile:
  make

Run:
  ./sdes_hash plaintext.txt 1010000010

Expected Output:
  Final CBC hash of plaintext.txt = 0xA7
  Binary: 0b10100111
