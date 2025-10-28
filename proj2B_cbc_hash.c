#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "proj1B_sdes.h"

// Helper to read key from key.txt if not passed via CLI
int read_key_from_file(const char *filename, uint16_t *out_key10) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;
    char buf[64];
    if (!fgets(buf, sizeof(buf), f)) { fclose(f); return -1; }
    fclose(f);
    return sdes_parse_key10_bits(buf, out_key10);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <inputfile> [10-bit-key]\n", argv[0]);
        fprintf(stderr, "If key not provided, program reads from key.txt\n");
        return 1;
    }

    const char *filename = argv[1];
    uint16_t key10 = 0;

    // 1️⃣ If key is provided in command line, parse it.
    if (argc >= 3) {
        if (sdes_parse_key10_bits(argv[2], &key10) != 0) {
            fprintf(stderr, "Invalid 10-bit key format (e.g., 1010000010)\n");
            return 1;
        }
    }
    // 2️⃣ Otherwise, read from key.txt
    else {
        if (read_key_from_file("key.txt", &key10) != 0) {
            fprintf(stderr, "Error: No key provided and key.txt not found or invalid.\n");
            return 1;
        }
        printf("Loaded key from key.txt\n");
    }

    // Generate subkeys
    uint8_t K1 = 0, K2 = 0;
    sdes_generate_subkeys(key10, &K1, &K2);

    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening input file");
        return 1;
    }

    uint8_t iv = 0x00;  // initialization vector
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        uint8_t plain = (uint8_t) ch;
        uint8_t temp = plain ^ iv;
        iv = sdes_encrypt_byte(temp, K1, K2);
    }
    fclose(fp);

    printf("Final CBC hash of %s = 0x%02X\n", filename, iv);
    printf("Binary: 0b");
    for (int i = 7; i >= 0; --i)
        printf("%d", (iv >> i) & 1);
    printf("\n");

    return 0;
}
