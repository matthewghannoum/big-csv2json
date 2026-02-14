#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/FieldMatchState.h"
#include "../include/Flags.h"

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

  for (int i = 0; i < lastBackSlashIndex; i++)
    targetDir[i] = filePath[i];

  targetDir[lastBackSlashIndex] = '\0';

  printf("%s %s %s %s \n", keyField, valueField, filePath, targetDir);

  int keyFieldPosition = -1;
  int valueFieldPosition = -1;
  int currentPosition = 0;
  bool isFirstLine = true;

  FieldMatchState *kFieldState = makeFieldMatchState(keyField);
  FieldMatchState *vFieldState = makeFieldMatchState(valueField);

  bool isKFieldValid;
  bool isVFeildValid;

  // Character that store the read
  // character
  char ch;

  // Opening file in reading mode
  FILE *fptr = fopen(filePath, "r");

  // Reading file character by character
  while ((ch = fgetc(fptr)) != EOF) {
    // printf("%c", ch);

    if (ch != ',') {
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

    if (isFirstLine && ch == '\n') {
      if (keyFieldPosition == -1) {
        fprintf(stderr, "Error: Could not find key field in csv.\n");
        return 1;
      }

      if (valueFieldPosition == -1) {
        fprintf(stderr, "Error: Could not find value field in csv.\n");
        return 1;
      }

      printf("%d %d\n", keyFieldPosition, valueFieldPosition);
      break;
    }
  }

  return 0;
}
