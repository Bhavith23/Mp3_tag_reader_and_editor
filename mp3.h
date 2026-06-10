#ifndef MP3_H
#define MP3_H

// Prototypes
int bytesToInt(unsigned char b[4]);
void intToBytes(int value, unsigned char b[4]);

void viewTags();
void editTags(int argc, char *argv[]);

#endif