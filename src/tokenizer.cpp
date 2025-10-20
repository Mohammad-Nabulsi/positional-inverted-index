#include "./headers/tokenizer.h"
#include <iostream>
#include <unordered_set>
#include <vector>
#include <sstream>
#include <fstream>
#include <unordered_set>
#include <unordered_map>
#include <filesystem>
#include <algorithm>
#include <string>

using namespace std;
namespace fs = filesystem;
const unordered_set<string> STOP_WORDS = { //Generated using GPT
    "a", "an", "and", "are", "as", "at", "be", "but", "by", "for",
    "if", "in", "into", "is", "it", "no", "not", "of", "on", "or",
    "such", "that", "the", "their", "then", "there", "these", "they",
    "this", "to", "was", "will", "with", "we", "he", "she", "from",
    "you", "your", "yours", "were", "where", "when", "what", "who",
    "whom", "why", "how", "up", "down", "out", "over", "under"
};



string strip(string token) {//To make sure tokens have no spaces before or after
    if (token.empty()) return token;
    int first_index = 0;
    int last_index = token.length() - 1;

    while (first_index < token.length() && token[first_index] == ' ')
        first_index++;
    while (last_index >= first_index && token[last_index] == ' ')
        last_index--;

    return token.substr(first_index, last_index - first_index + 1);
}

bool is_a_stop_word(string token) {//Ignore stop words and words with less than 3 letters
    return STOP_WORDS.count(token) || token.length() < 3;
}

vector<string> tokenize(const string& text) {//Convert each line to a strema of token 
    vector<string> tokens;
    stringstream ss(text);
    string word;

    while (ss >> word) {
        word = strip(word);
        if (is_a_stop_word(word)) continue;
        tokens.push_back(word);
    }
    return tokens;
}

void tokenize_file(string file_path, string file_name, int id) {
    vector<string> token_stream;
    ifstream file(file_path);
    if (!file.is_open()) { //make sure file is open
        cerr << "Error opening file: " << file_path << endl;
        return;
    }

    string line;
    while (getline(file, line)) { //read and tokenize line by line
        vector<string> tokens = tokenize(line);  
        token_stream.insert(token_stream.end(), tokens.begin(), tokens.end());
    }
    file.close();
    ofstream out("../data/token_stream.txt", ios::app); //write tokens from this file to the 
    //end  token stream file (if non existent make it)

    if (!out.is_open()) {
        cerr << "Error opening output file!" << endl;
        return;
    }
    //Seperator between docs indicating stream belong to which token
    out << "$$$$DOCID: " << id << endl;
    for (const string& token : token_stream) {
        out << token << endl;
    }

    out.close();

    cout << file_name << "\tTokenization complete. Tokens written to token_stream.txt" << endl;
}

void tokenize_all_files(string dir_path) {
    if (!fs::exists(dir_path) || !fs::is_directory(dir_path)) { //Check if it exist as a directory
        cerr << "❌ Directory not found: " << dir_path << endl;
        return;
    }
    ofstream clear_file("../data/token_stream.txt", ios::trunc); //Clean the file if processed before
    clear_file.close();

    ofstream mapping("../data/docId_filePath_mapping.csv", ios::trunc); //Create DocID file path mapping
    mapping << "DocID,FilePath\n";

    int doc_id = 1; // start IDs from 1

    for (const auto& entry : fs::directory_iterator(dir_path)) {
        if (entry.is_regular_file()) {          //Process all text documents in our corpus
            string extension = entry.path().extension().string();
            string filename = entry.path().filename().string();

            // Only process .txt files, and skip "token_stream.txt"
            if (extension == ".txt" && filename != "token_stream.txt" && filename != "normalized_token_stream.txt") {
                string file_path = entry.path().string();
                mapping << doc_id << "," << file_path << "\n";
                tokenize_file(file_path, filename, doc_id);
                doc_id++;
            }
        }
    }
}
