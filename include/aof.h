#ifndef AOF_H
#define AOF_H

#include <stdbool.h>
#include "kvstore.h"

// Append Only File state
typedef struct {
    int fd;           // File descriptor
    bool enabled;     // Persistence toggle
} AOFState;


// Core AOF functions
AOFState *aof_init(const char *filename);
void aof_append(AOFState *aof, const char *command);
void aof_close(AOFState *aof);
void aof_replay(HashTable *table, const char *filename);


#endif
