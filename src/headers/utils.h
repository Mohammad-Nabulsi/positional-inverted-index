#pragma once
#include <vector>
#include <string>
#include <unordered_map>


std::string docs_path(int docid);
void print_docs(const std::vector<std::pair<int, int>>& returned_docs);
//std::string get_term_by_doc_and_pos(const std::unordered_map<std::string, Term>& index, int docid, int pos);
void simple_linguistic_module();
