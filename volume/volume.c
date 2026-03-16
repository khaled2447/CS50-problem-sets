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
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

    uint8_t *header_buffer = malloc(HEADER_SIZE);

    fread(header_buffer, 1, HEADER_SIZE, input);
    fwrite(header_buffer, 1, HEADER_SIZE, output);

    free(header_buffer);

    int16_t *sample_buffer = malloc(2);

    while (fread(sample_buffer, 2, 1, input))
    {
        sample_buffer[0] *= factor;
        fwrite(sample_buffer, 2, 1, output);
    }
    free(sample_buffer);

    // Close files
    fclose(input);
    fclose(output);
}
