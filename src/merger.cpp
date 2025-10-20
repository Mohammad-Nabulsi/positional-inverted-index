#include "./headers/indexer.h"      // Needed for Term definition
#include "./headers/merger.h"       // Contains function declarations
#include <iostream>                  // For cout, cerr
#include <fstream>                   // For ifstream, ofstream
#include <sstream>                   // For stringstream
#include <string>                    // For std::string
#include <unordered_map>             // For std::unordered_map
#include <vector>                    // For std::vector
#include <filesystem>                // For std::filesystem
#include <algorithm>                 // For sort

using namespace std;
namespace fs = std::filesystem;  


void merge_terms(Term& dest, const Term& src) {
    for (auto& p : src.postings_list)
        for (int pos : p.positions)
            dest.add_posting(p.docid, pos);
}
unordered_map<string, Term> read_block(const string& filename) {
    unordered_map<string, Term> dict;
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return dict;
    }

    string line;
    while (getline(in, line)) {
        if (line.find('"') == string::npos) continue;

        size_t a = line.find('"') + 1; // extract term name 
        size_t b = line.find('"', a);
        string term_name = line.substr(a, b - a);
        Term t(term_name);

        size_t pos = line.find("{\"");//parse each documents position list and id
        while (pos != string::npos) {
            size_t id_start = pos + 2;
            size_t id_end = line.find('"', id_start);
            int docid = stoi(line.substr(id_start, id_end - id_start));

            size_t open = line.find('[', id_end);
            size_t close = line.find(']', open);
            string list = line.substr(open + 1, close - open - 1);

            stringstream ss(list);
            int num;
            char comma;
            while (ss >> num) {
                t.add_posting(docid, num);
                ss >> comma;
            }

            pos = line.find("{\"", close);
        }

        dict[t.term_name] = t;
    }

    in.close();
    return dict;
}

void multiway_merge(int num_blocks) {
    //Ignoring the memory issue and assuming memory will always fill
    unordered_map<string, Term> merged;

    for (int i = 1; i <= num_blocks; i++) {
        //read each block and add its content to dictionary if not added before if added merge terms contett
        string filename = "../blocks/block_" + to_string(i) + ".txt";
        auto block = read_block(filename);

        for (auto& [term, t] : block) {
            if (merged.count(term))
                merge_terms(merged[term], t);
            else
                merged[term] = t;
        }
    }

    vector<Term> all_terms;
    for (auto& [_, t] : merged)
        all_terms.push_back(t);
    //return sorted index
    sort(all_terms.begin(), all_terms.end(),
        [](const Term& a, const Term& b) { return a.term_name < b.term_name; });

    write_block(all_terms, "pos_inverted_index.json");

    cout << "Merged " << num_blocks << " blocks into pos_inverted_index.json with in the current work directory\n";
}

unordered_map<string, Term> load_inverted_index(const string& filename) {
    unordered_map<string, Term> index = read_block(filename);
    cout << " Loaded inverted index from " << filename
        << " (" << index.size() << " terms)\n";
    return index;
}