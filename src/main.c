#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/Flags.h"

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

  if (strcmp(flag1.name, "key-field") != 0 &&
      strcmp(flag2.name, "key-field") != 0) {
    printf("s %s\n", flag1.name);
    fprintf(stderr, "Error: Key field is missing.\n");
    return 1;
  }

  if (strcmp(flag1.name, "value-field") != 0 &&
      strcmp(flag2.name, "value-field") != 0) {
    fprintf(stderr, "Error: Value field is missing.\n");
    return 1;
  }

  if (strcmp(flag1.name, "key-field") == 0) {
    keyField = flag1.value;
    valueField = flag2.value;
  } else {
    keyField = flag2.value;
    valueField = flag1.value;
  }

  printf("%s %s \n", keyField, valueField);

  return 0;
}
