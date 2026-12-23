#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_set>
#include <cmath>
#include <chrono>
using namespace std;

const string DOCS_FILEPATH = "test_set/speed/documents/";
const string MAIN_FILEPATH = "test_set/speed/main_doc.txt";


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
    // load all document[sentence] vectors to another vector: sentences[doc][sentence] (1st sentence of document1.txt is sentences[0][0])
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


float compare_sentences(const vector<string>& main_words, const string& doc_sentence){
    // returns a similarity value for given sentences
    vector<string> doc_words = split_words(doc_sentence);
    unordered_set<string> main_seen;
    int matching_count = 0;

    for (int i = 0; i < main_words.size(); i++){
        // if the word is already compared, skip
        if (main_seen.count(main_words[i])) continue;
        main_seen.insert(main_words[i]);

        // traverse document sentence
        for (int j = 0; j < doc_words.size(); j++){
            if (main_words[i] == doc_words[j]){
                matching_count++;
                break;
            }
        }
    }

    return ((float)matching_count / main_seen.size());
}


pair<double, vector<pair<int, int>>> compare_doc(const vector<vector<string>>& all_main_words, const vector<string>& doc_sentences){
    // compares the main doc with only the given doc
    vector<pair<int, int>> matches; // {main_sent, doc_sent}
    for (int i = 0; i < all_main_words.size(); i++){
        for (int j = 0; j < doc_sentences.size(); j++){
            if (compare_sentences(all_main_words[i], doc_sentences[j]) >= 0.7){
                matches.push_back({i,j});
                break;
            }
        }
    }

    return {((double)matches.size() / (double)all_main_words.size())*100, matches};
}


void brute_force(const vector<string>& main_doc, const vector<vector<string>>& sentences, const vector<vector<string>>& all_main_words){
    //
    double sim;
    vector<pair<int, pair<float, vector<pair<int, int>>>>> sims; // {{doc, {sim, {{main1, doc1}, {main2, doc2}, ...}}}, ...}
    
    for (int i = 0; i < sentences.size(); i++){
        const pair<double, vector<pair<int, int>>>& comparison = compare_doc(all_main_words, sentences[i]);
        sim = comparison.first;

        // skip if similarity is 0
        if (sim == 0) continue;

        sims.push_back({i, {round(sim * 10) / 10, comparison.second}});
    }

    for (int j = 1; j <= sims.size(); j++){
        // sort
        int best = 0;
        for (int k = 1; k < sims.size(); k++){
            if (sims[k].second.first > sims[best].second.first){
                best = k;
            }
        }
        const vector<pair<int, int>>& matches = sims[best].second.second;

        cout << j << ") document" << sims[best].first + 1 << ".txt   similarity " << sims[best].second.first << "%   (" << matches.size() << " of " << all_main_words.size() << " sentences)" << endl;
        
        // print sentences
        int print_count = 0;
        for (int n = 0; n < matches.size() && print_count < 5; n++){
            cout << "   \"" << main_doc[matches[n].first] << "\"" << endl;
            cout << "   \"" << sentences[sims[best].first][matches[n].second] << "\"" << endl;
            print_count++;
        }
        if (matches.size() > 5) cout << "   ... and " << matches.size() - 5 << " more pairs" << endl;
        sims[best].second.first = -1;
    }
}


int main(){
    auto t1 = chrono::high_resolution_clock::now();

    vector<vector<string>> sentences = load_all();
    vector<string> main_doc = load_doc(MAIN_FILEPATH);
    vector<vector<string>> all_main_words;

    for (int i = 0; i < main_doc.size(); i++){
        all_main_words.push_back(split_words(main_doc[i]));
    }
    brute_force(main_doc, sentences, all_main_words);
    cout << endl;

    auto t2 = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> ms = t2 - t1;
    cout << "BRUTE FORCE " << ms.count() << " MS" << endl;
    
    return 0;
}