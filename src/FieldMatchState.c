#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *fieldName;
  int nameLength;
  int currentIndex;
  bool isSubstrValid;
} FieldMatchState;

FieldMatchState *makeFieldMatchState(char *fieldName) {
  FieldMatchState *f = malloc(sizeof(FieldMatchState));
  f->fieldName = fieldName;
  f->nameLength = strlen(fieldName);
  f->isSubstrValid = true;
  f->currentIndex = 0;

  return f;
}

void incrementIndex(FieldMatchState *state) {
  if (state->currentIndex != state->nameLength - 1)
    state->currentIndex++;
}

bool checkSubstrValid(FieldMatchState *state, char currentChar) {
  if (!state->isSubstrValid) {
    incrementIndex(state);
    return false;
  }

  if (currentChar != state->fieldName[state->currentIndex]) {
    incrementIndex(state);
    state->isSubstrValid = false;
    return false;
  }

  incrementIndex(state);

  return true;
}

void resetFieldMatchState(FieldMatchState *state) {
  state->currentIndex = 0;
  state->isSubstrValid = true;
}
