#include "omi.h"

//log file is created for each new match
void startLog(void)
{
    FILE *fp = fopen(LOG_FILE, "w");
    if (fp == NULL) {
        printf("Warning: cannot create log file.\n");
        return;
    }
    fprintf(fp, ">>>>>>OMI GAME LOG <<<<<<\n");
    fclose(fp);
}


void logEvent(const char *message)
{
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        printf("Warning: cannot open log file.\n");
        return;
    }
    fprintf(fp, "%s\n", message);
    fclose(fp);
}
