#include "aof.h"
#include <fcntl.h>     
#include <unistd.h>    
#include <string.h>   
#include <stdlib.h>   
#include <stdio.h>     

// Open logfile in appendmode
AOFState *aof_init(const char *filename) {
    AOFState *aof = malloc(sizeof(AOFState));
    if (!aof) return NULL;

    aof->fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (aof->fd < 0) {
        perror("AOF open failed");
        free(aof);
        return NULL;
    }

    aof->enabled = true;
    return aof;
}

// Append command to logfile
void aof_append(AOFState *aof, const char *command) {
    if (!aof || !aof->enabled) return;

    write(aof->fd, command, strlen(command));
    write(aof->fd, "\n", 1);
}

// Cleanup
void aof_close(AOFState *aof) {
    if (!aof) return;
    close(aof->fd);
    free(aof);
}

// AOF Replay 
void aof_replay(HashTable *table, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return; 

    char line[512];

    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\n")] = 0;

        if (strncmp(line, "SET ", 4) == 0) {
            char *key = strtok(line + 4, " ");
            char *value = strtok(NULL, "");
            if (key && value) {
                kv_insert(table, key, value);
            }
        }
        else if (strncmp(line, "DEL ", 4) == 0) {
            char *key = line + 4;
            kv_delete(table, key);
        }
    }

    fclose(f);
}
