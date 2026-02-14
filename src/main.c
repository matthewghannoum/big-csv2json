#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

  for (int i = 0; i < lastBackSlashIndex; i++) {
    printf("%c\n", filePath[i]);
    targetDir[i] = filePath[i];
  }

  targetDir[lastBackSlashIndex] = '\0';

  printf("%s %s %s %s \n", keyField, valueField, filePath, targetDir);

  return 0;
}
