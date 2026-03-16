#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint8_t BYTE;
int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("usage: ./recover file_name \n");
        return 1;
    }

    FILE *forensic_image = fopen(argv[1], "r");
    if (forensic_image == NULL)
    {
        printf("file could not be opened");
        return 1;
    }

    BYTE buffer[512];
    char filename[8];
    int current_file_c = 0;
    FILE *current_file = NULL;
    while (fread(buffer, sizeof(BYTE), 512, forensic_image))
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            if (current_file_c == 0)
            {
                sprintf(filename, "%03i.jpg", current_file_c);
                current_file = fopen(filename, "w");
            }
            else
            {
                fclose(current_file);
                sprintf(filename, "%03i.jpg", current_file_c);
                current_file = fopen(filename, "w");
            }
            current_file_c++;
        }
        if (current_file != NULL)
        {
            fwrite(buffer, sizeof(BYTE), 512, current_file);
        }
    }
    fclose(current_file);
    fclose(forensic_image);
}
