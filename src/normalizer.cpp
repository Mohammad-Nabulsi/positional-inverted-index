#include "./headers/normalizer.h"
#include <algorithm>
#include <cctype>
#include <string>

using namespace std;


string normalize(string token) { //Normalize each token
    string returned_token;
    transform(token.begin(), token.end(), token.begin(), ::tolower);//turn into lower case
    for (char c : token) {
        if (isalnum(c)) returned_token += c; //only keep alphabet and charecters
    }
    return returned_token;
}