#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// C O U N T E R M E A S U R E  (Or how to wipe all photographic evidence Harvard exists)

// JPEG Size Constant
const int JPEG_BLOCK = 512;

int main(int argc, char *argv[])
{
    // Check for correct command line arguments
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open memory card
    FILE *card = fopen(argv[1], "r+");

    if (card == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // Create transfer buffer
    uint8_t buffer[JPEG_BLOCK];

    // While there is data to read in the file
    while (fread(buffer, 1, JPEG_BLOCK, card) == JPEG_BLOCK)
    {
        // Check for JPEG Signature
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)

        { // Move to beginning of JPEG signature
            fseek(card, -JPEG_BLOCK, SEEK_CUR);

           // Corrupting ingredient
            uint8_t corruption = 0x00;

          // Corrupt JPEG_SIG
            fwrite(&corruption, 1, 1, card);

          // Advance cursor to next JPEG_BLOCK
          fseek(card, JPEG_BLOCK-1, SEEK_CUR);
        }
    }

    // All data read, close file, Harvard has been defeated
    fclose(card);
    return 0;
}
