#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3.h"

// convert 4 bytes (big-endian) to integer
int bytesToInt(unsigned char b[4]) 
{
    return (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
}

void viewTags() 
{
    FILE *fp;
    char header[10];
    char filename[100];   

    // ✅ get filename from user
    printf("Enter MP3 filename: ");
    scanf("%s", filename);

    // check file extension
    char *ext = strrchr(filename, '.');
    if (ext == NULL || strcmp(ext, ".mp3") != 0) 
    {
        printf("File is not mp3\n");
        return;
    }

    fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        printf("❌Error in the file❌\n");
        return;
    }

    // read 10-byte ID3 header
    if (fread(header, 1, 10, fp) != 10)
    {
        printf("❌couldn’t read header❌\n");
        fclose(fp);
        return;
    }

    // check ID3
    if (strncmp(header, "ID3", 3) != 0) 
    {
        printf("No ID3 tag\n");
        fclose(fp);
        return;
    }

    // only support ID3v2.3
    if (header[3] != 3) 
    {
        printf("Only ID3v2.3 supported\n");
        fclose(fp);
        return;
    }

    printf("\n--- MP3 TAG INFORMATION ---\n");

    while (1)
    {
        char frameID[5] = {0};
        unsigned char sizeBytes[4];
        char flags[2];
        int frameSize;

        if (fread(frameID, 1, 4, fp) != 4) 
            break;

        if (frameID[0] == 0) 
            break;  // reached padding

        if (fread(sizeBytes, 1, 4, fp) != 4)
            break;

        frameSize = bytesToInt(sizeBytes);

        if (frameSize <= 0)
            break;

        if (fread(flags, 1, 2, fp) != 2) 
            break;

        char *data = malloc(frameSize + 1);

        if (data == NULL) 
        {
            printf("❌No memory❌\n");
            fclose(fp);
            return;
        }

        if (fread(data, 1, frameSize, fp) != frameSize) 
        {
            free(data);
            break;
        }
        data[frameSize] = '\0';

        char *val = data + 1; // skip encoding byte

        if (strcmp(frameID, "TIT2") == 0)
            printf(" Title   : %s\n", val);
        else if (strcmp(frameID, "TPE1") == 0)
            printf(" Artist  : %s\n", val);
        else if (strcmp(frameID, "TALB") == 0)
            printf(" Album   : %s\n", val);
        else if (strcmp(frameID, "TYER") == 0)
            printf(" Year    : %s\n", val);
        else if (strcmp(frameID, "TCON") == 0)
            printf(" Genre   : %s\n", val);
        else if (strcmp(frameID, "COMM") == 0) {
            char *p = (char *)(data + 1);
            printf(" Comment : ");
            for (int i = 0; i < frameSize - 1; i++) 
            {
                if (p[i] == '\0')
                    continue;
                putchar(p[i]);
            }
            putchar('\n');
        }

        free(data);
    }

    fclose(fp);
}
