#pragma once
#include <string>
#include <vector>
#include <unordered_map>

std::vector<std::string> linguistic_process_query(const std::string& query);
std::vector<std::pair<int, int>> find_query_documents(std::string phrase_query, int skipped_words = 0, int tolerance = 0);
