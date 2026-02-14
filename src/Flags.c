#include <assert.h>
#include <stdbool.h>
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
