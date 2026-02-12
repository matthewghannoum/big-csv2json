typedef struct HashTable HashTable;

HashTable *makeHashTable(int numBins);

void addItem(HashTable *table, char *key, char *value);

void showHashTable(HashTable *table);

void showBinUsage(HashTable *table, int groupBinSize);
