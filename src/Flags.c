#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/Flags.h"

FlagResult getFlag(char *arg) {
  FlagResult result;

  int argLength = strlen(arg);

  if (argLength < 3 || arg[0] != '-') {
    result.isContainFlag = false;
    return result;
  }

  int startIndex = 1;
  if (arg[1] == '-')
    startIndex = 2;
  int endIndex = -1;

  for (int i = startIndex; i < argLength; i++) {
    char c = arg[i];

    if (c == '=') {
      endIndex = i;
      break;
    }
  }

  if (endIndex == -1) {
    result.isContainFlag = false;
    return result;
  }

  char *flagName = malloc((endIndex + 1) * sizeof(char));
  assert(flagName != NULL);

  for (int i = startIndex; i < endIndex; i++)
    flagName[i - startIndex] = arg[i];

  flagName[endIndex] = '\0';

  int valueLength = argLength - endIndex - 1;

  char *flagValue = malloc((valueLength + 1) * sizeof(char));
  assert(flagValue != NULL);

  for (int i = endIndex + 1; i < argLength; i++) {
    flagValue[i - endIndex - 1] = arg[i];
  }

  flagValue[valueLength] = '\0';

  result.isContainFlag = true;
  result.name = flagName;
  result.value = flagValue;

  return result;
}

Flags getAllFlags(int argc, char *argv[]) {
  if (argc != 4) {
    fprintf(stderr, "Error: Invalid flag(s).\n");
    exit(1);
  }

  // char *keyField;
  // char *valueField;
  // char *filePath;

  FlagResult flag1 = getFlag(argv[1]);
  FlagResult flag2 = getFlag(argv[2]);
  FlagResult flag3 = getFlag(argv[3]);

  if (!flag1.isContainFlag || !flag2.isContainFlag) {
    fprintf(stderr, "Error: Invalid flag(s).\n");
    exit(1);
  }

  if (strcmp(flag1.name, "key-field") != 0 &&
      strcmp(flag2.name, "key-field") != 0 &&
      strcmp(flag3.name, "key-field") != 0) {
    printf("s %s\n", flag1.name);
    fprintf(stderr, "Error: Key field is missing.\n");
    exit(1);
  }

  if (strcmp(flag1.name, "value-field") != 0 &&
      strcmp(flag2.name, "value-field") != 0 &&
      strcmp(flag3.name, "value-field") != 0) {
    fprintf(stderr, "Error: Value field is missing.\n");
    exit(1);
  }

  if (strcmp(flag1.name, "file-path") != 0 &&
      strcmp(flag2.name, "file-path") != 0 &&
      strcmp(flag3.name, "file-path") != 0) {
    fprintf(stderr, "Error: Value field is missing.\n");
    exit(1);
  }

  Flags flags;

  if (strcmp(flag1.name, "key-field") == 0) {
    flags.keyField = flag1.value;

    if (strcmp(flag2.name, "value-field") == 0) {
      flags.valueField = flag2.value;
      flags.filePath = flag3.value;
    } else {
      flags.valueField = flag3.value;
      flags.filePath = flag2.value;
    }
  } else if (strcmp(flag2.name, "key-field") == 0) {
    flags.keyField = flag2.value;

    if (strcmp(flag1.name, "value-field") == 0) {
      flags.valueField = flag1.value;
      flags.filePath = flag3.value;
    } else {
      flags.valueField = flag3.value;
      flags.filePath = flag1.value;
    }
  } else {
    flags.keyField = flag3.value;

    if (strcmp(flag1.name, "value-field") == 0) {
      flags.valueField = flag1.value;
      flags.filePath = flag2.value;
    } else {
      flags.valueField = flag2.value;
      flags.filePath = flag1.value;
    }
  }

  return flags;
}
