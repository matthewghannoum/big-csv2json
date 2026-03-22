#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/Config.h"
#include "../include/Flags.h"
#include "../include/HashTable.h"
#include "../include/LLString.h"
#include "../include/ProcessFirstLine.h"

int main(int argc, char *argv[]) {
  // read flags

  Flags flags = getAllFlags(argc, argv);

  // create target dir for json output

  int filePathLength = strlen(flags.filePath);

  char *targetFilePath = malloc((filePathLength + 2) * sizeof(char));
  assert(targetFilePath != NULL);

  for (int i = 0; i < filePathLength - 3; i++)
    targetFilePath[i] = flags.filePath[i];

  char *ext = "json";

  for (int i = filePathLength - 3; i < filePathLength + 1; i++)
    targetFilePath[i] = ext[i - (filePathLength - 3)];

  targetFilePath[filePathLength + 1] = '\0';

  // open csv file to enable reading lines

  FILE *fptr = fopen(flags.filePath, "r");

  if (fptr == NULL) {
    printf("Failed to open file.\n");
    return 1;
  }

  // read the first line of the csv to get the column index/position
  // of the key and value fields targeted

  FirstLineResult flResult =
      processFirstLine(fptr, flags.keyField, flags.valueField);

  if (!flResult.isValidFields)
    return 1;

  int kFieldPos = flResult.kFieldPos;
  int vFieldPos = flResult.vFieldPos;

  // iterate over each line in csv to get key-value pairs

  int commaIndex = 0;

  HashTable *ht = makeHashTable(10000); // TODO: calculate bins

  LLString *keyStr = makeLLString();
  LLString *valueStr = makeLLString();

  char buffer[BUFFER_SIZE];

  while (fgets(buffer, sizeof(buffer), fptr) != NULL) {
    for (int i = 0; i < strlen(buffer); i++) {
      char ch = buffer[i];

      if (ch == ',') {
        commaIndex++;
        continue;
      }

      if (ch == '\n') {
        char *key = createString(keyStr);
        char *value = createString(valueStr);

        addItem(ht, key, value);

        freeLLString(keyStr);
        freeLLString(valueStr);

        keyStr = makeLLString();
        valueStr = makeLLString();

        commaIndex = 0;
        continue;
      }

      if (commaIndex == kFieldPos)
        appendChar(keyStr, ch);

      if (commaIndex == vFieldPos)
        appendChar(valueStr, ch);
    }
  }

  fclose(fptr);

  showHashTable(ht);

  hashTableToJson(ht, targetFilePath);

  return 0;
}
