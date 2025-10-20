#pragma once
#include <string>
#include <vector>

void tokenize_all_files(std::string dir_path);
void tokenize_file(std::string file_path, std::string file_name, int id);
std::vector<std::string> tokenize(const std::string& text);
bool is_a_stop_word(std::string token);
std::string strip(std::string token);