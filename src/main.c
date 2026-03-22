#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/FieldMatchState.h"
#include "../include/Flags.h"
#include "../include/HashTable.h"
#include "../include/LLString.h"

#define BUFFER_SIZE 20

typedef struct {
  bool isValidFields;
  int kFieldPos;
  int vFieldPos;
} FirstLineResult;

FirstLineResult processFirstLine(FILE *fptr, char *keyField, char *valueField) {
  FirstLineResult result;

  int keyFieldPosition = -1;
  int valueFieldPosition = -1;
  int currentPosition = 0;

  FieldMatchState *kFieldState = makeFieldMatchState(keyField);
  FieldMatchState *vFieldState = makeFieldMatchState(valueField);

  bool isKFieldValid = false;
  bool isVFeildValid = false;

  char buffer[BUFFER_SIZE];

  while (fgets(buffer, sizeof(buffer), fptr) != NULL) {
    for (int i = 0; i < strlen(buffer); i++) {
      char ch = buffer[i];

      if (ch != ',' && ch != '\n') {
        isKFieldValid = checkSubstrValid(kFieldState, ch);
        isVFeildValid = checkSubstrValid(vFieldState, ch);
      } else {
        if (keyFieldPosition == -1) {
          if (isKFieldValid) {
            keyFieldPosition = currentPosition;
          } else {
            resetFieldMatchState(kFieldState);
          }
        }

        if (valueFieldPosition == -1) {
          if (isVFeildValid) {
            valueFieldPosition = currentPosition;
          } else {
            resetFieldMatchState(vFieldState);
          }
        }

        currentPosition++;
      }
    }

    if (strchr(buffer, '\n') != NULL)
      break;
  }

  if (keyFieldPosition == -1) {
    fprintf(stderr, "Error: Could not find key field in csv.\n");
    result.isValidFields = false;
    return result;
  }

  if (valueFieldPosition == -1) {
    fprintf(stderr, "Error: Could not find value field in csv.\n");
    result.isValidFields = false;
    return result;
  }

  result.isValidFields = true;
  result.kFieldPos = keyFieldPosition;
  result.vFieldPos = valueFieldPosition;

  return result;
}

int main(int argc, char *argv[]) {
  Flags flags = getAllFlags(argc, argv);

  int filePathLength = strlen(flags.filePath);

  char *targetFilePath = malloc((filePathLength + 2) * sizeof(char));
  assert(targetFilePath != NULL);

  for (int i = 0; i < filePathLength - 3; i++)
    targetFilePath[i] = flags.filePath[i];

  char *ext = "json";

  for (int i = filePathLength - 3; i < filePathLength + 1; i++)
    targetFilePath[i] = ext[i - (filePathLength - 3)];

  targetFilePath[filePathLength + 1] = '\0';

  FILE *fptr = fopen(flags.filePath, "r");

  if (fptr == NULL) {
    printf("Failed to open file.\n");
    return 1;
  }

  FirstLineResult flResult =
      processFirstLine(fptr, flags.keyField, flags.valueField);

  if (!flResult.isValidFields)
    return 1;

  int kFieldPos = flResult.kFieldPos;
  int vFieldPos = flResult.vFieldPos;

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
