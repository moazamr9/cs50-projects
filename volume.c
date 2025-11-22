// Modifies the volume of an audio file

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Number of bytes in .wav header
const int HEADER_SIZE = 44;

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open files and determine scaling factor
    FILE *input = fopen(argv[1], "rb");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "wb");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

    // Copy the header of the volume file in to other variable.
    uint8_t header[HEADER_SIZE];

    // Read the header from the input file.
    int bytes_read = fread(header, sizeof(uint8_t), HEADER_SIZE, input);

    // Check if it read correctly or not.
    if (bytes_read != HEADER_SIZE)
    {
        return 1;
    }

    // Write the header into the output file.
    fwrite(header, sizeof(uint8_t), HEADER_SIZE, output);
    // A variable to store the sample in it.
    int16_t sample;
    // Loop over all volume file.
    while (fread(&sample, sizeof(int16_t), 1, input) == 1)
    {
        // Multiply the sample by the number user want.
        sample = sample * factor;
        // Write the new value to the new file.
        fwrite(&sample, sizeof(int16_t), 1, output);
    }

    // Close files
    fclose(input);
    fclose(output);
}
