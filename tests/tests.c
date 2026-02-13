#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/HashTable.h"

#define RAND_SEED 4312
#define NUM_KEYS 1000
#define NUM_ITEMS 100000

typedef struct {
  char *key;
  char *value;
} KeyValue;

char *getRandomString(int minLength, int maxLength) {
  int length = (rand() % maxLength + 1) + minLength;

  char *string = malloc(length * sizeof(char));
  assert(string != NULL);

  for (int i = 0; i < length; i++) {
    char letter = 97 + (rand() % 26);
    string[i] = letter;
  }

  return string;
}

bool testKeyRetrieval(KeyValue *kvList, HashTable *ht) {
  int numKeysMissing = 0;
  int numValuesMissing = 0;

  for (int i = 0; i < NUM_ITEMS; i++) {
    KeyValue kv = kvList[i];
    // printf("Number: %d | Key: %s | Value: %s\n", i, kv.key, kv.value);

    HashResult result = getValues(ht, kv.key);

    if (!result.foundKey) {
      printf("Key not found.\n");
      numKeysMissing++;
      continue;
    }

    bool isFoundValue = false;

    for (int j = 0; j < result.numValues; j++) {
      if (strcmp(result.values[j], kv.value) == 0) {
        isFoundValue = true;
        break;
      }
    }

    if (!isFoundValue) {
      printf("Value not found.\n");
      numValuesMissing++;
    }
  }

  bool isTestPassed = numKeysMissing == 0 && numValuesMissing == 0;

  if (isTestPassed) {
    printf("Test 1 Passed.\n");
  } else {
    printf("Test 1 Failed:\nNumber of keys missing: %d | Number of values "
           "missing: %d.\n",
           numKeysMissing, numValuesMissing);
  }

  return isTestPassed;
}

bool testNonKeyRejection(KeyValue *kvList, HashTable *ht) {
  for (int i = 0; i < 10; i++) {
    char *inValidKey =
        getRandomString(40, 40); // keys inserted into ht were of max length 30

    HashResult result = getValues(ht, inValidKey);

    if (result.foundKey) {
      printf("Test 2 Failed: Non-existent key found: %s\n", inValidKey);
      return false;
    }
  }

  printf("Test 2 Passed.\n");

  return true;
}

int main() {
  srand(RAND_SEED);

  printf("Generating random key-values from seed: %d\n", RAND_SEED);

  char **keys = malloc(NUM_KEYS * sizeof(char *));
  assert(keys != NULL);

  for (int i = 0; i < NUM_KEYS; i++) {
    keys[i] = getRandomString(1, 30);
  }

  KeyValue *kvs = malloc(NUM_ITEMS * sizeof(KeyValue));
  assert(kvs != NULL);

  for (int i = 0; i < NUM_ITEMS; i++) {
    KeyValue kv;
    kv.key = keys[rand() % NUM_KEYS];
    kv.value = getRandomString(1, 30);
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

  printf("\n");

  testKeyRetrieval(kvs, ht);

  printf("\n");

  testNonKeyRejection(kvs, ht);

  return 0;
}
