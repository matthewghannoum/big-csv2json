#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "../include/Config.h"
#include "../include/FieldMatchState.h"
#include "../include/ProcessFirstLine.h"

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
