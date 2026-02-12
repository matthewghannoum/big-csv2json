#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "../include/HashTable.h"

#define RAND_SEED 4312
#define NUM_KEYS 1000
#define NUM_ITEMS 100000

typedef struct {
  char *key;
  char *value;
} KeyValue;

char *getRandomString() {
  int length = (rand() % 31) + 1;

  char *string = malloc(length * sizeof(char));
  assert(string != NULL);

  for (int i = 0; i < length; i++) {
    char letter = 97 + (rand() % 26);
    string[i] = letter;
  }

  return string;
}

int main() {
  srand(RAND_SEED);

  printf("Generating random key-values from seed: %d\n", RAND_SEED);

  char **keys = malloc(NUM_KEYS * sizeof(char *));
  assert(keys != NULL);

  for (int i = 0; i < NUM_KEYS; i++) {
    keys[i] = getRandomString();
  }

  KeyValue *kvs = malloc(NUM_ITEMS * sizeof(KeyValue));
  assert(kvs != NULL);

  for (int i = 0; i < NUM_ITEMS; i++) {
    KeyValue kv;
    kv.key = keys[rand() % NUM_KEYS];
    kv.value = getRandomString();
    kvs[i] = kv;
  }

  int numBins = (int)(0.9 * NUM_KEYS); // to test hash collisions

  printf("Adding %d unique keys into %d bins\n", NUM_KEYS, numBins);

  HashTable *ht = makeHashTable(numBins);

  for (int i = 0; i < NUM_ITEMS; i++) {
    addItem(ht, kvs[i].key, kvs[i].value);
  }

  showHashTable(ht);

  printf("\n");

  showBinUsage(ht, 10);

  return 0;
}
