#include "./headers/stemmer.h"
#include <cstring>
#include <string>
#include <iostream>

#if __has_include("./headers/porter_stemmer.h")
#include "./headers/porter_stemmer.h"
#define HAS_PORTER
#else
#pragma message("⚠️ Porter Stemmer not found — continuing without stemming.")
#endif

std::string apply_stem(const std::string& token) {
#ifdef HAS_PORTER
    // Use the Porter stemmer implementation
    char buffer[256];
    strcpy(buffer, token.c_str());

    // stem() comes from porter_stemmer.h
    int end = stem(buffer, 0, strlen(buffer) - 1);
    buffer[end + 1] = '\0';

    return std::string(buffer);
#else
    // If no stemmer file found, just return the token unchanged
    return token;
#endif
}