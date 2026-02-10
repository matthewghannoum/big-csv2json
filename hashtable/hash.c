#include <math.h>
#include <string.h>

int polyRollHash(char *string, int numBins) {
  int length = strlen(string);

  int hash = 0;

  for (int i = 0; i < length; i++) {
    hash += string[i] * pow(hash, i); // string[i] is an ASCII code
  }

  return hash % numBins;
}

int hash(char *string, int numBins, char *algorithm) {
  if (strcmp(algorithm, "poly-roll"))
    return polyRollHash(string, numBins);

  return polyRollHash(string, numBins); // default
}
