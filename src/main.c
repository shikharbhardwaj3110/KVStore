#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "kvstore.h"
#include "aof.h"

int main() {
    // Create the hash table
    HashTable *table = kv_create();

    // Replay AOF (load previous database)
    aof_replay(table, "data.aof");

    // Enable AOF for new writes
    AOFState *aof = aof_init("data.aof");
    table->userdata = aof;

    char command[256];

    printf("KVStore started with AOF persistence. Type 'exit' to quit.\n");

    // REPL 
    while (1) {
        printf("> ");
        if (!fgets(command, sizeof(command), stdin))
            break;

        command[strcspn(command, "\n")] = 0; 

        // SET command
        if (strncmp(command, "set ", 4) == 0) {
            char *key = strtok(command + 4, " ");
            char *value = strtok(NULL, "");

            if (key && value) {
                kv_insert(table, key, value);
                printf("OK\n");
            } else {
                printf("ERROR: usage: set <key> <value>\n");
            }
        }

        // GET command
        else if (strncmp(command, "get ", 4) == 0) {
            char *key = command + 4;
            char *value = kv_get(table, key);

            if (value)
                printf("%s\n", value);
            else
                printf("NULL\n");
        }

        // DELETE command
        else if (strncmp(command, "delete ", 7) == 0) {
            char *key = command + 7;
            kv_delete(table, key);
            printf("OK\n");
        }

        // EXIT command
        else if (strcmp(command, "exit") == 0) {
            break;
        }

        else {
            printf("Unknown command. Try: set, get, delete, exit.\n");
        }
    }

    // Cleanup
    aof_close(aof);
    kv_free(table);

    return 0;
}
