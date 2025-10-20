#include <fstream>
#include <iostream>
#include <filesystem>
#include <algorithm>
#include <set>
#include <sstream>
#include <unordered_map>
#include <vector>
#include "./headers/indexer.h"

using namespace std;
namespace fs = std::filesystem;

const std::string PROJECT_ROOT = "../";

Posting::Posting(int id) : docid(id) {}  

void Posting::add_position(int pos) {
    positions.push_back(pos);
}

Term::Term(std::string name) : term_name(std::move(name)) {}

void Term::add_posting(int docid, int pos) {
    // Check if doc already exists in postings_list
    for (auto &posting : postings_list) {
        if (posting.docid == docid) {
            posting.add_position(pos);
            return;
        }
    }
    // Otherwise create a new one
    Posting new_post(docid);
    new_post.add_position(pos);
    postings_list.push_back(new_post);
}

std::set<int> Term::get_docs() const {
    std::set<int> docs;
    for (const auto &p : postings_list) {
        docs.insert(p.docid);
    }
    return docs;
}

std::vector<int> Term::get_posting_positions(int doc_id) const {
    for (const auto &p : postings_list) {
        if (p.docid == doc_id)
            return p.positions;
    }
    return {};
}

void write_block(const vector<Term>& terms, const string& filename) {
    //Write each SPIMi block to blocks directory
    namespace fs = filesystem;

    // Create directory "blocks" if it doesn't exist
    fs::path dir = fs::path(PROJECT_ROOT) / "blocks";
    if (!fs::exists(dir)) {
        fs::create_directory(dir);
    }

    // Combine directory + filename
    fs::path filepath = dir / filename;

    ofstream out(filepath);
    if (!out.is_open()) {
        cerr << "Error: Could not open file for writing: " << filepath << endl;
        return;
    }

    out << "{\n";  
    // write block terms and its posting and positions in the given JSON format specified in the file
    //But stored as .txt for blocks for eaaseness of reading them
    for (size_t i = 0; i < terms.size(); i++) {
        const Term& t = terms[i];
        out << "  \"" << t.term_name << "\": [" << t.postings_list.size();

        for (auto& p : t.postings_list) {
            out << ", {\"" << p.docid << "\": [";
            for (size_t j = 0; j < p.positions.size(); j++) {
                out << p.positions[j];
                if (j + 1 < p.positions.size()) out << ", ";
            }
            out << "]}";
        }

        out << " ]";
        if (i + 1 < terms.size()) out << ",";
        out << "\n";
    }

    out << "}\n";
    out.close();

    cout << "Block written to: " << filepath << endl;
}

bool memory_available(size_t current_terms) {
    return current_terms < 100; // dummy memory available stimulation function
}

int spimi(const string& token_path) {
    unordered_map<string, Term> dictionary;
    ifstream in(token_path);
    string line;
    int docid = -1, pos = 1, block_id = 1;

    while (getline(in, line)) {
        if (line.rfind("$$$$DOCID:", 0) == 0) { 
            docid = stoi(line.substr(10)); 
            pos = 1;
            continue;
        }

        string token = line;

        //if not already in dictionary add it
        if (!dictionary.count(token)) 
            dictionary[token] = Term(token);

        dictionary[token].add_posting(docid, pos++);

        if (!memory_available(dictionary.size())) {
            // flush to disk
            vector<Term> sorted_terms;
            for (auto& kv : dictionary)
                sorted_terms.push_back(kv.second);
            sort(sorted_terms.begin(), sorted_terms.end(),
                [](const Term& a, const Term& b) { return a.term_name < b.term_name; });

            write_block(sorted_terms, "block_" + to_string(block_id++) + ".txt");
            dictionary.clear();
        }
    }

    // flush remaining
    vector<Term> sorted_terms;
    for (auto& kv : dictionary)
        sorted_terms.push_back(kv.second);
    sort(sorted_terms.begin(), sorted_terms.end(),
        [](const Term& a, const Term& b) { return a.term_name < b.term_name; });
    write_block(sorted_terms, "block_" + to_string(block_id) + ".txt");

    return block_id; //current num of blocks
}

