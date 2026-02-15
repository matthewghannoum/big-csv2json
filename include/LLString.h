typedef struct LLString LLString;

LLString *makeLLString();

void appendChar(LLString *llStr, char ch);

char *createString(LLString *llStr);

void freeLLString(LLString *llStr);
