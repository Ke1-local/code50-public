#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

//updated version modularized, gracefull error handling if card == null for instance, robustness improved if a jpeg is not


#define DATABLOCKSIZE 512
bool findjpegheader(uint8_t buffer[DATABLOCKSIZE]);
int extractfile (FILE **img, int *totaljpegsfound, bool *jpegfound, uint8_t buffer[DATABLOCKSIZE]);



int main(int argc, char *argv[])
{
    // Accept a single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open the memory card
    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        return 1;
    }

    // Create a buffer for a block of data
    uint8_t buffer[DATABLOCKSIZE];

    int totaljpegsfound = 0; // in order to keep track of what jpeg we are on, relevant for the naming of the files using sprintf()
    bool jpegfound = false;
    FILE *img = NULL;  // the file pointer where the image data to be recovered, will be stored.

    // While there's still data left to read from the memory card
    while (fread(buffer, 1, 512, card) == 512)
    {
        // Create JPEGs from the data. Open jpeg and write if jpeg header found. Like: ###.peg
        // starting with 000.jpeg.
        if (findjpegheader(buffer))
        {
            if (extractfile(&img, &totaljpegsfound, &jpegfound, buffer) == 1)
            {
                return 1;
            }
        }
        else if (jpegfound == true) /// if already writing to a jpeg continue writing
        {
            fwrite(buffer, 1, 512, img);
        }
        else /// what is read is not a jpeg so set to jpegfound to false and continue reading
        {
            jpegfound = false;
        }
    }
    fclose(card);
    if (img != NULL)
    {
        fclose(img);
    }

}











int extractfile (FILE **img, int *totaljpegsfound, bool *jpegfound, uint8_t buffer[DATABLOCKSIZE])
{
    char jpegfile[8];
    if (*img != NULL) /// the jpeg found is not the first, so close the one before
    {
        fclose(*img);

    }
    sprintf(jpegfile, "%03i.jpg", *totaljpegsfound); /// open a new jpeg file, and indicate a jpeg was found with jpegfound
    *img = fopen(jpegfile, "w");
    if (*img == NULL)
    {
        return 1;
    }
    fwrite(buffer, 1, 512, *img);
    (*totaljpegsfound)++;
    *jpegfound = true;
    return 0;
}



bool findjpegheader(uint8_t buffer[DATABLOCKSIZE])
{
    if ((buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff) &&
            ((buffer[3] & 0xf0) == 0xe0))
        {
            return true;
        }
    return false;
}
