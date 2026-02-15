#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct StringNode {
  char ch;
  struct StringNode *next;
} StringNodeT;

typedef struct {
  StringNodeT *head;
  int length;
} LLString;

LLString *makeLLString() {
  LLString *str = malloc(sizeof(LLString));
  assert(str != NULL);

  str->head = NULL;
  str->length = 0;

  return str;
}

void appendChar(LLString *llStr, char ch) {
  StringNodeT *s = malloc(sizeof(StringNodeT));
  assert(s != NULL);

  s->ch = ch;
  s->next = NULL;

  if (llStr->head == NULL) {
    llStr->head = s;
  } else {
    StringNodeT *cur = llStr->head;

    while (cur->next != NULL) {
      cur = cur->next;
    }

    cur->next = s;
  }

  llStr->length++;
}

char *createString(LLString *llStr) {
  char *str = malloc((llStr->length + 1) * sizeof(char));
  assert(str != NULL);

  StringNodeT *cur = llStr->head;
  int index = 0;

  while (cur != NULL) {
    str[index] = cur->ch;

    index++;
    cur = cur->next;
  }

  str[llStr->length] = '\0';

  return str;
}

void freeLLString(LLString *llStr) {
  StringNodeT *cur = llStr->head;

  while (cur != NULL) {
    StringNodeT *next = cur->next;
    free(cur);
    cur = next;
  }

  llStr->head = NULL;
}
