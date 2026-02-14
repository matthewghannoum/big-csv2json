#include <stdbool.h>

typedef struct FieldMatchState FieldMatchState;

FieldMatchState *makeFieldMatchState(char *fieldName);

bool checkSubstrValid(FieldMatchState *state, char currentChar);

void resetFieldMatchState(FieldMatchState *state);
