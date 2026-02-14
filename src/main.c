#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool isContainFlag;
  char *flag;
} FlagResult;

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

  char *flag = malloc((endIndex + 1) * sizeof(char));
  assert(flag != NULL);

  for (int i = startIndex; i < endIndex; i++)
    flag[i - startIndex] = arg[i];

  flag[endIndex] = '\0';

  result.isContainFlag = true;
  result.flag = flag;

  return result;
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Error: Invalid flag(s).\n");
    return 1;
  }

  char *keyField;
  char *valueField;

  FlagResult flag1 = getFlag(argv[1]);
  FlagResult flag2 = getFlag(argv[2]);

  if (!flag1.isContainFlag || !flag2.isContainFlag) {
    fprintf(stderr, "Error: Invalid flag(s).\n");
    return 1;
  }

  if (strcmp(flag1.flag, "key-field") != 0 &&
      strcmp(flag2.flag, "key-field") != 0) {
    printf("s %s\n", flag1.flag);
    fprintf(stderr, "Error: Key field is missing.\n");
    return 1;
  }

  if (strcmp(flag1.flag, "value-field") != 0 &&
      strcmp(flag2.flag, "value-field") != 0) {
    fprintf(stderr, "Error: Value field is missing.\n");
    return 1;
  }

  if (strcmp(flag1.flag, "key-field") == 0) {
    keyField = argv[1];
    valueField = argv[2];
  } else {
    keyField = argv[2];
    valueField = argv[1];
  }

  printf("%s %s \n", keyField, valueField);

  return 0;
}
