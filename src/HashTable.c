#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/HashTable.h"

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

struct HashTable {
  List *bins; // array of KeyNode linked list
  int size;
};

int polyRollHash(char *string, int numBins) {
  int length = strlen(string);

  int hash = 0;

  for (int i = 0; i < length; i++) {
    hash += string[i] * pow(131, length - i - 1); // string[i] is an ASCII code
  }

  return hash % numBins;
}

int hash(char *string, int numBins, char *algorithm) {
  if (strcmp(algorithm, "poly-roll") == 0)
    return polyRollHash(string, numBins);

  return polyRollHash(string, numBins); // default
}

HashTable *makeHashTable(int numBins) {
  List *tableItems = malloc(numBins * sizeof(List));
  assert(tableItems != NULL);

  HashTable *table = malloc(sizeof(HashTable));
  table->bins = tableItems;
  table->size = numBins;

  return table;
}

KeyNodeT *addKeyNode(HashTable *table, int index, char *key) {
  KeyNodeT *cur = table->bins[index];

  // search for existing key
  while (cur != NULL) {
    if (strcmp(cur->key, key) == 0)
      return cur;
    cur = cur->next;
  }

  // not found: append new node
  KeyNodeT *keyNode = malloc(sizeof(KeyNodeT));
  assert(keyNode != NULL);
  keyNode->key = strdup(key);
  keyNode->numValues = 0;
  keyNode->valueHead = NULL;
  keyNode->next = NULL;

  // insert at head if empty, else append
  KeyNodeT **pp = &table->bins[index];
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

  newValueNode->value = strdup(value);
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

HashResult getValues(HashTable *ht, char *key) {
  HashResult hr;

  int index = hash(key, ht->size, "poly-roll");

  KeyNodeT *keyNode = ht->bins[index];

  while (keyNode != NULL) {
    if (strcmp(keyNode->key, key) == 0)
      break;
    keyNode = keyNode->next;
  }

  if (keyNode == NULL) {
    hr.foundKey = false;
    hr.numValues = 0;
    hr.values = NULL;
    return hr;
  }

  char **values = malloc(keyNode->numValues * sizeof(char *));
  assert(values != NULL);

  ValueNodeT *valueNode = keyNode->valueHead;
  int valueIndex = 0;

  while (valueNode != NULL) {
    values[valueIndex] = valueNode->value;

    valueNode = valueNode->next;
    valueIndex++;
  }

  hr.foundKey = true;
  hr.values = values;
  hr.numValues = keyNode->numValues;

  return hr;
}

void showHashTable(HashTable *table) {
  for (int i = 0; i < table->size; i++) {
    KeyNodeT *keyNode = table->bins[i];

    if (keyNode == NULL)
      continue;

    printf("Index/Hash %d:\n", i);

    while (keyNode != NULL) {
      printf("\tKey: %s\n", keyNode->key);

      ValueNodeT *valueNode = keyNode->valueHead;

      while (valueNode != NULL) {
        printf("\t\tValue: %s\n", valueNode->value);
        valueNode = valueNode->next;
      }

      keyNode = keyNode->next;
    }
  }
}

void showBinUsage(HashTable *table, int groupBinSize) {
  int *numItems = calloc(groupBinSize, sizeof(int));

  int groupSize = table->size / groupBinSize;

  for (int i = 0; i < table->size; i++) {
    KeyNodeT *keyNode = table->bins[i];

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

int indexOfLastNonEmptyBin(HashTable *ht) {
  int index = -1;

  for (int i = 0; i < ht->size; i++) {
    if (ht->bins[i] != NULL)
      index = i;
  }

  return index;
}

int valueType(char *value) {
  char *endptr1;

  strtol(value, &endptr1, 10);

  if (!(endptr1 == value || *endptr1 != '\0'))
    return 1; // int

  char *endptr2;

  strtof(value, &endptr2);

  if (value != endptr2)
    return 2; // float

  return 3; // string
}

void hashTableToJson(HashTable *ht, char *filePath) {
  FILE *fptr = fopen(strcat(filePath, "/output.json"), "w");

  if (fptr == NULL) {
    fprintf(stderr, "Error: Target file could not written to.");
    exit(1);
  }

  fputs("{\n", fptr);

  int size = ht->size;

  int lastNonEmptyIndex = indexOfLastNonEmptyBin(ht);

  for (int i = 0; i < size; i++) {
    KeyNodeT *keyCur = ht->bins[i];

    while (keyCur != NULL) {
      fprintf(fptr, "\t\"%s\": [\n", keyCur->key);

      ValueNodeT *valCur = keyCur->valueHead;

      while (valCur != NULL) {
        if (valueType(valCur->value) == 3) {
          fprintf(fptr, "\t\t\"%s\"", valCur->value);
        } else {
          fprintf(fptr, "\t\t%s", valCur->value);
        }

        if (valCur->next != NULL)
          fputc(',', fptr);

        fputc('\n', fptr);

        valCur = valCur->next;
      }

      fputs("\t]", fptr);

      if (i != lastNonEmptyIndex || keyCur->next != NULL)
        fputc(',', fptr);

      fputc('\n', fptr);

      keyCur = keyCur->next;
    }
  }

  fputs("}", fptr);
}
