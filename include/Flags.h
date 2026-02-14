#ifndef FLAGS_H
#define FLAGS_H

#include <stdbool.h>

typedef struct {
  bool isContainFlag;
  char *name;
  char *value;
} FlagResult;

FlagResult getFlag(char *arg);
#endif
