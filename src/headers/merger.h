#pragma once
#include <string>
#include <unordered_map>   
#include "../headers/indexer.h"

using namespace std;

void merge_terms(Term& dest, const Term& src);
std::unordered_map<std::string, Term> read_block(const std::string& filename);
void multiway_merge(int num_blocks);
std::unordered_map<std::string, Term> load_inverted_index(const std::string& filename = "../blocks/pos_inverted_index.json");
