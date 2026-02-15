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
  if (argc != 4) {
    fprintf(stderr, "Error: Invalid flag(s).\n");
    return 1;
  }

  char *keyField;
  char *valueField;
  char *filePath;

  FlagResult flag1 = getFlag(argv[1]);
  FlagResult flag2 = getFlag(argv[2]);
  FlagResult flag3 = getFlag(argv[3]);

  if (!flag1.isContainFlag || !flag2.isContainFlag) {
    fprintf(stderr, "Error: Invalid flag(s).\n");
    return 1;
  }

  if (strcmp(flag1.name, "key-field") != 0 &&
      strcmp(flag2.name, "key-field") != 0 &&
      strcmp(flag3.name, "key-field") != 0) {
    printf("s %s\n", flag1.name);
    fprintf(stderr, "Error: Key field is missing.\n");
    return 1;
  }

  if (strcmp(flag1.name, "value-field") != 0 &&
      strcmp(flag2.name, "value-field") != 0 &&
      strcmp(flag3.name, "value-field") != 0) {
    fprintf(stderr, "Error: Value field is missing.\n");
    return 1;
  }

  if (strcmp(flag1.name, "file-path") != 0 &&
      strcmp(flag2.name, "file-path") != 0 &&
      strcmp(flag3.name, "file-path") != 0) {
    fprintf(stderr, "Error: Value field is missing.\n");
    return 1;
  }

  if (strcmp(flag1.name, "key-field") == 0) {
    keyField = flag1.value;

    if (strcmp(flag2.name, "value-field") == 0) {
      valueField = flag2.value;
      filePath = flag3.value;
    } else {
      valueField = flag3.value;
      filePath = flag2.value;
    }
  } else if (strcmp(flag2.name, "key-field") == 0) {
    keyField = flag2.value;

    if (strcmp(flag1.name, "value-field") == 0) {
      valueField = flag1.value;
      filePath = flag3.value;
    } else {
      valueField = flag3.value;
      filePath = flag1.value;
    }
  } else {
    keyField = flag3.value;

    if (strcmp(flag1.name, "value-field") == 0) {
      valueField = flag1.value;
      filePath = flag2.value;
    } else {
      valueField = flag2.value;
      filePath = flag1.value;
    }
  }

  int filePathLength = strlen(filePath);
  int lastBackSlashIndex = -1;

  for (int i = filePathLength - 1; i >= 0; i--) {
    char c = filePath[i];

    if (c == '/') {
      lastBackSlashIndex = i;
      break;
    }
  }

  char *targetDir = malloc(lastBackSlashIndex + 1 * sizeof(char));
  assert(targetDir != NULL);

  for (int i = 0; i < lastBackSlashIndex; i++)
    targetDir[i] = filePath[i];

  targetDir[lastBackSlashIndex] = '\0';

  FILE *fptr = fopen(filePath, "r");

  if (fptr == NULL) {
    printf("Failed to open file.\n");
    return 1;
  }

  FirstLineResult flResult = processFirstLine(fptr, keyField, valueField);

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

  hashTableToJson(ht, targetDir);

  return 0;
}
