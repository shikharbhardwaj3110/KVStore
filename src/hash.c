#include <stddef.h>
#include "hash.h"
#include "kvstore.h"  // for TABLE_SIZE

// HASHFUNCTION - DJB2
unsigned int hash(const char *str) {
    unsigned int hash = 5381; // INIT SEED
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;  // SHIFT + ADD
    }
    return hash & (TABLE_SIZE - 1);  // TABLE_SIZE POWER OF 2
}
