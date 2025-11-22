#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Open the memory card to read from it.
    FILE *memory_card = fopen("card.raw", "r");
    if (memory_card == NULL)
    {
        // Couldn't open the file.
        return 1;
    }

    // Make an array to store the 512 byte on it.
    uint8_t buffer[512];

    // Loop over the memory
    while (true)
    {
        // Read 512 byte from the memory card.
        fread(memory_card, 8, 512, buffer);

        // Check if the memory card ended or not.
        if (buffer[0] == NULL)
        {
            // Memory card ended so close the memory card.
            fclose(memory_card);

            // End of the program.
            return 0;
        }
    }
}
