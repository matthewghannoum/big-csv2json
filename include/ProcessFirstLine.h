#ifndef PROCESS_FL_H
#define PROCESS_FL_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
  bool isValidFields;
  int kFieldPos;
  int vFieldPos;
} FirstLineResult;

FirstLineResult processFirstLine(FILE *fptr, char *keyField, char *valueField);
#endif
