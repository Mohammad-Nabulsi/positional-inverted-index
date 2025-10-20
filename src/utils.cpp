
#include "./headers/normalizer.h"
#include "./headers/utils.h"
//#include "./headers/indexer.h"
#include "./headers/stemmer.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

void simple_linguistic_module() { // Use prior funcitons to create a naive linguistic model
    const string INPUT_PATH = "../data/token_stream.txt";
    const string OUTPUT_PATH = "../data/normalized_token_stream.txt";

    ifstream in(INPUT_PATH);
    if (!in.is_open()) {
        cerr << "Error opening " << INPUT_PATH << endl;
        return;
    }

    ofstream out(OUTPUT_PATH, ios::trunc); //Creste file if non existent , empty it otherwise
    if (!out.is_open()) {
        cerr << "Error opening " << OUTPUT_PATH << endl;
        return;
    }

    string token;
    while (in >> token) {
        if (token == "$$$$DOCID:") {
            string doc_num;
            in >> doc_num;
            // Write the whole header line exactly
            out << "$$$$DOCID: " << doc_num << endl;
            continue;
        }

        token = normalize(token);
        if (token.empty()) continue; //if was all whitespaces



        token = apply_stem(token);
        if (!token.empty())
            out << token << '\n';
    }

    in.close();
    out.close();
    cout << "Linguistic module complete. "
        << "Normalized + stemmed tokens written to "
        << OUTPUT_PATH << endl;
}




string docs_path(int docid) { //return path for given doc ID
    ifstream file("../data/docId_filePath_mapping.csv");
    if (!file.is_open()) {
        cerr << "Error: Could not open docId_filePath_mapping.csv" << endl;
        return "";
    }
    string line;
    bool skip_header = true;

    while (getline(file, line)) {
        if (skip_header) {
            skip_header = false;
            continue;
        }

        stringstream ss(line);
        string id_str, path;
        if (getline(ss, id_str, ',') && getline(ss, path)) {
            try {
                if (stoi(id_str) == docid) {
                    if (!path.empty() && path.back() == '\r')
                        path.pop_back();
                    return path;
                }
            }
            catch (...) {
                continue;
            }
        }
    }
    return "";
}

void print_docs(const vector <pair<int, int >> &returned_docs) { //print all relevant docs for that query
    if (returned_docs.empty()) {
        cout << "Query not present in any of the documents\n";
        return;
    }
    vector<pair<int, int>> docs_sorted = returned_docs;

    sort(docs_sorted.begin(), docs_sorted.end(),
        [](const pair<int, int>& a, const pair<int, int>& b) {
            return a.second > b.second; // sort by count descending
        });


    for (const auto& [docid, count] : docs_sorted) {
        string path = docs_path(docid);
        if (path.empty()) {
            cout << "Doc ID " << docid << " not found." << endl;
            continue;
        }

        string name = filesystem::path(path).filename().string();

        cout << "Doc name: " << name
            << ", Doc ID: " << docid
            << " || Count: " << count
            << ", Doc path: " << path
            << endl;
    }
}

// string get_term_by_doc_and_pos(const unordered_map<string, Term>& index, int docid, int pos) { //for debugging
//     for (const auto& [term, t] : index) {
//         for (const auto& p : t.postings_list) {
//             if (p.docid == docid) {
//                 for (int position : p.positions) {
//                     if (position == pos) {
//                         return term;  // found exact match
//                     }
//                 }
//             }
//         }
//     }
//     return "";  // not found
// }