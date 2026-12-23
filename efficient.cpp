#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <chrono>
using namespace std;

// filepath configurations
const string DOCS_FILEPATH = "test_set/speed/documents/";
const string MAIN_FILEPATH = "test_set/speed/main_doc.txt";


unsigned long long hash_word(const string& word){
    // hash the given word
    unsigned long long h = 0;
    for (unsigned char c : word){
        h = h * 37 + c;
    }
    return h;
}


vector<string> load_doc(string filepath){
    // load a document as a vector: doc[sentence] (1st sentence of document1.txt is doc[0])
    vector<string> doc;
    ifstream file(filepath);
    string line;
    string sentence;

    // check if the file is open
    if (!file.is_open()){
        cout << "File " + filepath + " cannot be opened." << endl;
        return doc;
    }

    // loop lines
    while (getline(file, line)){
        if (line.empty()){
            continue;
        }
        for (char c : line){
            if (c == ' ' && sentence.empty()) continue;
            sentence += c;
            if (c == '.' || c == '!' || c == '?'){
                doc.push_back(sentence);
                sentence.clear();
            }
        }
    }

    file.close();
    return doc;
}


vector<vector<string>> load_all(){
    // load all document[sentence] vectors to another vector: sentences[doc][vector] (1st sentence of document1.txt is sentences[0][0])
    vector<vector<string>> sentences;

    for (int i = 1; ; i++){
        string filepath = DOCS_FILEPATH + "document" + to_string(i) + ".txt";

        // to check every file without a boundary
        ifstream test(filepath);
        if (!test.is_open()){
            break;
        }
        test.close();

        sentences.push_back(load_doc(filepath));
    }

    return sentences;
}


vector<string> split_words(const string& sentence){
    // split and normalize words in the sentence
    string word;
    vector<string> words;

    for (char c : sentence){
        // add the character if it is alpha numeric
        if (isalnum(c)){
            word += tolower(c);
        } else if (!word.empty()){
            words.push_back(word);
            word.clear();
        }
    }

    // add to vector if it is non-empty
    if (!word.empty()){
        words.push_back(word);
    }

    return words;
}


unordered_map<unsigned long long, vector<pair<int, int>>> build_table(const vector<vector<string>>& sentences){
    // build the hash table. hash_word(word) -> list of (document, sentence) pairs
    unordered_map<unsigned long long, vector<pair<int, int>>> word_table;
    vector<string> words;
    unsigned long long hash;

    // main loop to traverse through every document, sentence and word
    for (int i = 0; i < sentences.size(); i++){
        for (int j = 0; j < sentences[i].size(); j++){
            words = split_words(sentences[i][j]);

            // adding evvery word to a hash table as table[hash] = [doc_index, sent_index]
            for (int k = 0; k < words.size(); k++){
                hash = hash_word(words[k]);

                // check if the word already exists in the same sentence
                if (!word_table[hash].empty() && word_table[hash].back() == make_pair(i, j)) continue;
                word_table[hash].push_back({i, j});
            }
        }
    }

    return word_table;
}


vector<pair<pair<int, int>, float>> sentence_match(const string& main_sentence, const unordered_map<unsigned long long, vector<pair<int, int>>>& table){
    // match the main_doc's sentences to document word table
    unsigned long long whash;
    vector<pair<pair<int, int>, float>> matches; // matches = {((d1,s1), sim), ((d1,s2), sim), ...}
    vector<string> main_words = split_words(main_sentence);

    unordered_map<long long, int> counter;
    unordered_set<unsigned long long> seen;

    for (int i = 0; i < main_words.size(); i++){
        whash = hash_word(main_words[i]);
        // skip if the word is already checked
        if (seen.count(whash)) continue;
        seen.insert(whash);

        auto row = table.find(whash);
        // skip if the word is not in the table
        if (row == table.end()) continue;
        
        for (int j = 0; j < row->second.size(); j++){
            long long counter_hash = row->second[j].first * 1000000LL + row->second[j].second;
            counter[counter_hash]++;
        }
    }

    for (auto& item : counter){
        float sent_sim = (float)item.second / seen.size();
        if (sent_sim >= 0.7){
            int d = item.first / 1000000;
            int s = item.first % 1000000;

            matches.push_back({{d, s}, sent_sim});
        }
    }

    return matches;
}


pair<vector<pair<int, double>>, unordered_map<int, int>> doc_similarity(const vector<string>& main_doc, const vector<vector<pair<pair<int, int>, float>>>& all_matches){
    // similarity of the documents and how many of the sentences match for each document
    vector<pair<int, double>> similarities;
    unordered_map<int, int> counter; // to get the number of sentences that match with the main_doc.txt
    double sim;


    for (int i = 0; i < main_doc.size(); i++){
        const auto& matches = all_matches[i];
        
        unordered_set<int> matched_docs;                        
        for (int j = 0; j < matches.size(); j++){
            matched_docs.insert(matches[j].first.first);
        }
        for (auto doc : matched_docs){
            counter[doc]++;
        }
    }

    for (auto item : counter){
        sim = item.second * 100.0 / main_doc.size();
        sim = round(sim * 10) / 10;
        similarities.push_back({item.first, sim});
    }

    return {similarities, counter};
}


void print_output(const vector<string>& main_doc, const vector<vector<string>>& sentences, const pair<vector<pair<int, double>>, unordered_map<int, int>>& sim_count, const vector<vector<pair<pair<int, int>, float>>>& all_matches){
    /*
    OUTPUT STRUCTURE:
    documenta.txt   similarity: xx.x%   (x of y sentences)
    sentence1 from main
    sentence1 from document
    sentence2 from main
    ...

    documentb.txt   similarity: xx.x%   (x of y sentence)
    sentence1 from main
    sentence1 from document
    ...
    */

    vector<pair<int, double>> similarities = sim_count.first;
    const unordered_map<int, int>& counts = sim_count.second;

    for (int i = 1; i <= similarities.size(); i++){
        
        // getting the greatest similarity first
        int best = 0;
        for (int j = 0; j < similarities.size(); j++){
            if (similarities[j].second > similarities[best].second) best = j;
        }

        int doc = similarities[best].first;
        double sim = similarities[best].second;
        similarities[best].second = -1;
        const int& num_of_matches = counts.at(doc);

        // doc, similarity
        cout << i << ") document" << doc + 1 << ".txt   similarity " << sim << "%   (" << num_of_matches << " of " << main_doc.size() << " sentences)" << endl;
        
        // sentences
        int print_count = 0;
        for (int k = 0; k < main_doc.size() && print_count < 5; k++){
            const auto& matches = all_matches[k];
            
            for (int n = 0; n < matches.size() && print_count < 5; n++){
                if (matches[n].first.first == doc){
                    cout << "   \"" << main_doc[k] << "\"" << endl;
                    cout << "   \"" << sentences[doc][matches[n].first.second] << "\"" << endl;
                    print_count++;
                }
            }
        }
        if (num_of_matches > 5) cout << "   ... and " << num_of_matches - 5 << " more pairs" << endl;
    }
}


int main(){
    auto t1 = chrono::high_resolution_clock::now();

    vector<vector<string>> sentences = load_all();
    vector<string> main_doc = load_doc(MAIN_FILEPATH);
    unordered_map<unsigned long long, vector<pair<int, int>>> table = build_table(sentences);

    vector<vector<pair<pair<int, int>, float>>>  all_matches; // variable makes so that we don't have to call sentence_match() every time
    for (int i = 0; i < main_doc.size(); i++){
        all_matches.push_back(sentence_match(main_doc[i], table));
    }

    auto sim_count = doc_similarity(main_doc, all_matches);
    print_output(main_doc, sentences, sim_count, all_matches);

    auto t2 = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> ms = t2 - t1;

    cout << endl;
    cout << "EFFICIENT " << ms.count() << " MS" << endl;

    return 0;
}