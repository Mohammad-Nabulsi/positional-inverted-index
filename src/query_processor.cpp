#include "./headers/tokenizer.h"
#include "./headers/query_processor.h"
#include "./headers/indexer.h"
#include "./headers/merger.h"
#include "./headers/normalizer.h"
#include "./headers/stemmer.h"
#include <algorithm>
#include <unordered_map>
#include <set>
#include <iostream>
using namespace std;

vector<string> linguistic_process_query(const string& query) {//apply the same to query
    vector<string> tokens = tokenize(query);
    vector<string> processed;

    for (string token : tokens) {
        token = normalize(token);
        if (token.empty() ) continue;
        
 //My backup incase stemmer is removed to still funciton correctly GPT coded
        token = apply_stem(token);



        


        if (!token.empty()) processed.push_back(token);
    }
    return processed;
}




vector<pair<int, int>> find_query_documents(string phrase_query, int skipped_words, int tolerance) {

    if (skipped_words > 0) { 
        //Either a tolerance of a n amount of words to bemissing between words of the query or tolerance between words
        tolerance = 0;
    }
    //Tolerance for proximity query, both defaulted to  0 to make it regular phrase query
    unordered_map<string, Term> inverted_index = load_inverted_index();

    vector<string> tokens = linguistic_process_query(phrase_query); // apply linguistic module on query

    // Return docs initially containing all terms
    vector<set<int>> doc_sets;
    doc_sets.reserve(tokens.size());

    for (string token : tokens) {
        auto it = inverted_index.find(token);
        if (it != inverted_index.end()) {
            doc_sets.emplace_back(it->second.get_docs());
        }
    }

    // Intersect all term doc sets
    set<int> result_docs;
    if (!doc_sets.empty()) {
        result_docs = doc_sets[0];
        for (int i = 1; i < doc_sets.size(); i++) {
            set<int> tmp;
            set_intersection(result_docs.begin(), result_docs.end(),
                doc_sets[i].begin(), doc_sets[i].end(),
                inserter(tmp, tmp.begin()));
            result_docs.swap(tmp);
            if (result_docs.empty()) break;
        }
    }

    vector<pair<int, int>> returned_docs;

    for (int doc : result_docs) {
        vector<vector<int>> pos;  // collect all term positions for this doc

        // collect all position lists for this doc
        for (const string& token : tokens) {
            auto it = inverted_index.find(token);
            if (it != inverted_index.end()) {
                pos.push_back(it->second.get_posting_positions(doc));
            }
        }

        // skip docs missing any term positions
        if (pos.size() != tokens.size()) continue;

        int phrase_count = 0;

        // check if terms occur consecutively or within tolerance
        for (int p0 : pos[0]) {
            bool consecutive = true;
            int last_pos = p0;
            for (size_t i = 1; i < pos.size(); i++) {
                bool found_next = false;
                for (int pi : pos[i]) {

                    if (tolerance >  0) {
                        if (pi - last_pos >= 1 && pi - last_pos <= 1 + tolerance) {
                            last_pos = pi; 
                            found_next = true;
                            break;
                        }
                    }
                    else {

                        if (pi - p0 >= (int)i && pi - p0 <= (int)i + skipped_words) {
                            found_next = true;
                            break;
                        }
                    }
                   

                }
                if (!found_next) {
                    consecutive = false;
                    break;
                }
            }
            if (consecutive) {
                phrase_count++;
            }
        }

        if (phrase_count > 0)
            returned_docs.emplace_back(doc, phrase_count);
    }

    return returned_docs;
}