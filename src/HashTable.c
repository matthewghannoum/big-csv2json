#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *key;
  char *value;
} HashItem;

typedef struct Node {
  HashItem item;
  struct Node *next;
} NodeT;

typedef NodeT *List;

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

void addItem(HashTable *table, char *key, char *value) {
  int index = hash(key, table->size, "poly-roll");
  // List listItem = table->items[index];

  NodeT *node = malloc(sizeof(NodeT));

  HashItem item;
  item.key = key;
  item.value = value;

  node->item = item;

  if (table->items[index] == NULL) {
    table->items[index] = node;
    return;
  }

  NodeT *currentNode = table->items[index];

  while (currentNode->next != NULL) {
    currentNode = currentNode->next;
  }

  currentNode->next = node;
}

void showHashTable(HashTable *table) {
  for (int i = 0; i < table->size; i++) {
    NodeT *currentNode = table->items[i];

    if (currentNode == NULL)
      continue;

    printf("Index/Hash %d:\n", i);

    while (currentNode != NULL) {
      printf("\tKey: %s | Value: %s\n", currentNode->item.key,
             currentNode->item.value);
      currentNode = currentNode->next;
    }
  }
}

void showBinUsage(HashTable *table, int groupBinSize) {
  int *numItems = calloc(groupBinSize, sizeof(int));

  int groupSize = table->size / groupBinSize;

  for (int i = 0; i < table->size; i++) {
    NodeT *currentNode = table->items[i];

    while (currentNode != NULL) {
      numItems[i / groupSize]++;
      currentNode = currentNode->next;
    }
  }

  printf("Number of items per bin:\n");

  for (int i = 0; i < groupBinSize; i++) {
    printf("| Bins %d to %d: %d\n", i * groupSize, ((i + 1) * groupSize) - 1,
           numItems[i]);
  }
}
