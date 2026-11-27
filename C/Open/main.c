#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{

    if (argc != 2)
    {
        printf("No argument or invalid argument.\nUse \"--help / -h\" for help.\n");
    }
    else
    {
        if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "/help") == 0)
        {
            printf("Usage: Directly write down your mathematical expression.\nFor example: 1+2-3\n");
        }
        else
        {
            FILE *fp = popen("/Users/nanami/Rubbish/C/Calculator/very_trashy_calculator", "w");

            if (fp == NULL)
            {
                perror("popen");
                return 1;
            }

            fprintf(fp, "%s", argv[1]);

            pclose(fp);
        }
    }

    return 0;
}