#ifndef CURY_KEYWORD_H
#define CURY_KEYWORD_H
#include "cury/token.h"

CuryTokenKind cury_keyword_lookup(CuryStringView lexeme);
#endif