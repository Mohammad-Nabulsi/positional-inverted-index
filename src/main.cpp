#include "headers/tokenizer.h"
#include "headers/normalizer.h"
#include "headers/stemmer.h"
#include "headers/indexer.h"
#include "headers/merger.h"
#include "headers/query_processor.h"
#include "headers/utils.h"
#include <iostream>
#include <string>

int main() {
    std::string path = "../corpus";

    tokenize_all_files(path);
    simple_linguistic_module();
    int blocks = spimi("../data/normalized_token_stream.txt");
    multiway_merge(blocks);

    int t;
    std::cout << "Enter number of test cases: ";
    std::cin >> t;
    std::cin.ignore();

    for (int i = 0; i < t; i++) {
        std::string query;
        std::cout << "\nEnter query #" << (i + 1) << ": ";
        getline(std::cin, query);

        auto docs = find_query_documents(query);
        print_docs(docs);
    }
}
