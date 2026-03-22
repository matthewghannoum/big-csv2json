#ifndef FLAGS_H
#define FLAGS_H

#include <stdbool.h>

typedef struct {
  bool isContainFlag;
  char *name;
  char *value;
} FlagResult;

typedef struct {
  char *keyField;
  char *valueField;
  char *filePath;
} Flags;

FlagResult getFlag(char *arg);
Flags getAllFlags(int argc, char *argv[]);
#endif
