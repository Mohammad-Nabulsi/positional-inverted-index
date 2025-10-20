#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <set>

class Posting {
public:
    int docid;
    std::vector<int> positions;
    Posting(int id);
    void add_position(int pos);
};

class Term {
public:
    std::string term_name;
    std::vector<Posting> postings_list;
    Term(std::string name = "");
    void add_posting(int docid, int pos);
    std::set<int> get_docs() const;
    std::vector<int> get_posting_positions(int doc_id) const;
};

bool memory_available(size_t current_terms);
void write_block(const std::vector<Term>& terms, const std::string& filename);
int spimi(const std::string& token_path);