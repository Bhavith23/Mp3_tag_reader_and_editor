#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3.h"

// converts int to 4 bytes (big-endian)
void intToBytes(int value, unsigned char b[4])
{
    b[0] = (value >> 24) & 0xFF;
    b[1] = (value >> 16) & 0xFF;
    b[2] = (value >> 8)  & 0xFF;
    b[3] = value & 0xFF;
}

void editTags(int argc, char *argv[]) 
{
    char buffer[1024];
    size_t n;

    FILE *fp = fopen("sample.mp3", "rb");       
    FILE *fp1 = fopen("output.mp3", "wb+");     

    if (fp == NULL || fp1 == NULL)
    {
        printf("❌File open error❌\n");
        return;
    }

    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0) 
    {
        fwrite(buffer, 1, n, fp1);
    }
    fclose(fp);

    rewind(fp1);

    unsigned char header[10];
    if (fread(header, 1, 10, fp1) != 10) 
    {
        printf("❌Could not read header❌\n");
        fclose(fp1);
        return;
    }

    char *tag = argv[2];       
    char *newValue = argv[3]; 
    char *filename = argv[4];
    char *frameID = NULL;  

    if (strcmp(tag, "t") == 0) 
    frameID = "TIT2"; 
    if (strcmp(tag, "a") == 0)
     frameID = "TPE1"; 
    if (strcmp(tag, "al") == 0) 
    frameID = "TALB"; 
    if (strcmp(tag, "y") == 0) 
    frameID = "TYER";
    if (strcmp(tag, "g") == 0)
     frameID = "TCON"; 
    if (strcmp(tag, "c") == 0) 
    frameID = "COMM"; 

    if (frameID == NULL) 
    {
        printf("❌Unknown tag option❌\n");
        fclose(fp1);
        return;
    }

    while (1) 
    {
        long framePos = ftell(fp1);     
        char frameHeader[10];

        if (fread(frameHeader, 1, 10, fp1) != 10) 
        break;

        if (frameHeader[0] == 0)
         break; 

        int frameSize = bytesToInt((unsigned char *)&frameHeader[4]);

        if (frameSize <= 0)
         break;

        if (strncmp(frameHeader, frameID, 4) == 0) 
        {
            int textLen = strlen(newValue);

            if (textLen > frameSize - 1) 
            {   
                printf("❌Warning: value too long, trimming.❌\n");
                textLen = frameSize - 1;
            }

            fseek(fp1, framePos + 10 + 1, SEEK_SET);
            fwrite(newValue, 1, textLen, fp1);

            for (int i = textLen; i < frameSize - 1; i++)
            {
                fputc(0, fp1);
            }

            printf("✅Updated %s to: %s✅\n", frameID, newValue);
            break;   
        } 
        else 
        {
            fseek(fp1, frameSize, SEEK_CUR);
        }
    }

    //remove the original file and rewrite the new filename with original file name
    fclose(fp1);

    if (remove(argv[4]) != 0) 
    {
        // ignore error if file doesn’t exist
    }
    if (rename("output.mp3", argv[4]) != 0) 
    {
        printf("Error renaming file\n");
    }
}
