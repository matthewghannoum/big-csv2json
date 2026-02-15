#ifndef HashTableH
#define HashTableH

typedef struct HashTable HashTable;

typedef struct {
  bool foundKey;
  char **values;
  int numValues;
} HashResult;

HashTable *makeHashTable(int numBins);

void addItem(HashTable *table, char *key, char *value);

HashResult getValues(HashTable *ht, char *key);

void showHashTable(HashTable *table);

void showBinUsage(HashTable *table, int groupBinSize);

void hashTableToJson(HashTable *ht, char *filePath);

#endif
