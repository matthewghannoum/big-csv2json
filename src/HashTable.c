#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// typedef struct {
//   char *key;
//   char *value;
// } HashItem;

typedef struct ValueNode {
  char *value;
  struct ValueNode *next;
} ValueNodeT;

typedef struct KeyNode {
  char *key;
  int numValues;
  ValueNodeT *valueHead;
  struct KeyNode *next;
} KeyNodeT;

typedef KeyNodeT *List;

typedef struct {
  List *items;
  int size;
} HashTable;

int polyRollHash(char *string, int numBins) {
  int length = strlen(string);

  int hash = 0;

  for (int i = 0; i < length; i++) {
    hash += string[i] * pow(26, length - i - 1); // string[i] is an ASCII code
  }

  return hash % numBins;
}

int hash(char *string, int numBins, char *algorithm) {
  if (strcmp(algorithm, "poly-roll"))
    return polyRollHash(string, numBins);

  return polyRollHash(string, numBins); // default
}

HashTable *makeHashTable(int numBins) {
  List *tableItems = malloc(numBins * sizeof(List));
  assert(tableItems != NULL);

  HashTable *table = malloc(sizeof(HashTable));
  table->items = tableItems;
  table->size = numBins;

  return table;
}

KeyNodeT *addKeyNode(HashTable *table, int index, char *key) {
  KeyNodeT *cur = table->items[index];

  // search for existing key
  while (cur != NULL) {
    if (strcmp(cur->key, key) == 0)
      return cur;
    cur = cur->next;
  }

  // not found: append new node
  KeyNodeT *keyNode = malloc(sizeof(KeyNodeT));
  assert(keyNode != NULL);
  keyNode->key = key;
  keyNode->numValues = 0;
  keyNode->next = NULL;

  // insert at head if empty, else append
  KeyNodeT **pp = &table->items[index];
  while (*pp != NULL)
    pp = &(*pp)->next;
  *pp = keyNode;

  return keyNode;
}

void addItem(HashTable *table, char *key, char *value) {
  int index = hash(key, table->size, "poly-roll");

  KeyNodeT *keyNode = addKeyNode(table, index, key);

  ValueNodeT *newValueNode = malloc(sizeof(ValueNodeT));
  assert(newValueNode != NULL);

  newValueNode->value = value;
  newValueNode->next = NULL;

  if (keyNode->valueHead == NULL) {
    keyNode->valueHead = newValueNode;
  } else {
    ValueNodeT *valueNode = keyNode->valueHead;

    while (valueNode->next != NULL) {
      valueNode = valueNode->next;
    }

    valueNode->next = newValueNode;
  }

  keyNode->numValues++;
}

void showHashTable(HashTable *table) {
  for (int i = 0; i < table->size; i++) {
    KeyNodeT *keyNode = table->items[i];

    if (keyNode == NULL)
      continue;

    printf("Index/Hash %d:\n", i);

    while (keyNode->next != NULL) {
      keyNode = keyNode->next;
    }

    printf("\tKey: %s\n", keyNode->key);

    ValueNodeT *valueNode = keyNode->valueHead;

    while (valueNode != NULL) {
      printf("\t\tValue: %s\n", valueNode->value);
      valueNode = valueNode->next;
    }
  }
}

void showBinUsage(HashTable *table, int groupBinSize) {
  int *numItems = calloc(groupBinSize, sizeof(int));

  int groupSize = table->size / groupBinSize;

  for (int i = 0; i < table->size; i++) {
    KeyNodeT *keyNode = table->items[i];

    while (keyNode != NULL) {
      numItems[i / groupSize]++;
      keyNode = keyNode->next;
    }
  }

  printf("Number of keys per bin:\n");

  for (int i = 0; i < groupBinSize; i++) {
    printf("| Bins %d to %d: %d\n", i * groupSize, ((i + 1) * groupSize) - 1,
           numItems[i]);
  }
}
