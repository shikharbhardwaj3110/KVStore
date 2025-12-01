#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "kvstore.h"

int main() {
    HashTable *table = kv_create();
    char command[256];

    printf("KVStore started. Type 'exit' to quit.\n");

    // REPL 
    while(1) {
        printf("> ");
        if(!fgets(command, sizeof(command), stdin))
            break;
        command[strcspn(command, "\n")] = 0;

        if(strncmp(command, "set ", 4) == 0) 
        {
            char *key = strtok(command + 4, " ");
            char *value = strtok(NULL, "");
            if(key && value) {
                kv_insert(table, key, value);
                printf("OK\n");
            } else {
                printf("ERROR: usage: set <key> <value>\n");
            }
        }
        else if (strncmp(command, "get ", 4) == 0) {
            char *key = command + 4;
            char *value = kv_get(table, key);
            if (value)
                printf("%s\n", value);
            else
                printf("NULL\n");
        }
        else if(strncmp(command, "delete ", 7) == 0) 
        {
            char *key = command + 7;
            kv_delete(table, key);
            printf("OK\n");
        }
        else if(strcmp(command, "exit") == 0) 
        {
            break;
        }
        else {
            printf("Unknown command. Try: set, get, delete, exit.\n");
        }
    }

    kv_free(table);
    return 0;
}
