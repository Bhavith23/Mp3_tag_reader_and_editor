#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3.h"


// help menu
void printHelp() 
{
    printf("USAGE OF TAGS\n");
    printf("./a.out -v file(view mp3 tag)\n\n");
    printf("./a.out -e y 2025 file(example for edit file)\n");
    printf(" -t   Modifies a Title tag\n");
    printf(" -a   Modifies an Artist tag\n");
    printf(" -al  Modifies an Album tag\n");
    printf(" -y   Modifies a Year tag\n");
    printf(" -c   Modifies a Comment tag\n");
    printf(" -g   Modifies a Genre tag\n");
    printf(" -h   Displays this help info\n");
    printf(" -v   Prints version info\n");
}



int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("❌Error in the arguement command line❌\n");
        return 1;
    }

    if (strcmp(argv[1], "-v") == 0) 
    {
        if (argc != 3)
        {
            printf("Enter the correct arguements\n");
            return 1;
        }
        viewTags();
    }
    else if (strcmp(argv[1], "-e") == 0) 
    {
        if (argc != 5) 
        {
            printf("Enter the correct arguements\n");
            return 1;
        }
        editTags(argc, argv); 
    }
    else if (strcmp(argv[1], "-h") == 0) 
    {
        printHelp();
    }
    else 
    {
        printf("❌Invalid option: %s❌\n", argv[1]);
        return 1;
    }

    return 0;
}
