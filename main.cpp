#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <limits>
using namespace std;

struct Bigram {
    string first;
    string second;
    int count;
};

string cleanWord(string word) {
    string cleaned;
    for (char letter : word) {
        unsigned char c = static_cast<unsigned char>(letter);
        if (isalnum(c) || c == '\'') {
            cleaned += static_cast<char>(tolower(c));
        }
    }
    return cleaned;
}

vector<string> splitWords(string text) {
    vector<string> words;
    istringstream input(text);
    string word;
    while (input >> word) {
        word = cleanWord(word);
        if (!word.empty()) {
            words.push_back(word);
        }
    }
    return words;
}

class LanguageModel {
private:
    vector<string> words;
    vector<Bigram> bigrams;

public:
    bool loadCorpus(string fileName);
    int findBigram(string first, string second) const;
    void addBigram(string first, string second);
    void train();
    vector<int> findPredictions(string word) const;
    string randomWord() const;
    int getWeight(int count, int temperature) const;
    string predict(string word, int temperature) const;
    string generate(string prompt, int temperature) const;
    void showStats() const;
};

bool LanguageModel::loadCorpus(string fileName) {
    ifstream input(fileName);
    if (!input) {
        return false;
    }
    words.clear();
    bigrams.clear();
    string word;
    while (input >> word) {
        word = cleanWord(word);
        if (!word.empty()) {
            words.push_back(word);
        }
    }
    return words.size() >= 1500;
}

// Linear search: look through the vector for an existing pair of words.
int LanguageModel::findBigram(string first, string second) const {
    for (int i = 0; i < static_cast<int>(bigrams.size()); i++) {
        if (bigrams[i].first == first && bigrams[i].second == second) {
            return i;
        }
    }
    return -1;
}

void LanguageModel::addBigram(string first, string second) {
    int index = findBigram(first, second);
    if (index == -1) {
        bigrams.push_back({first, second, 1});
    } else {
        bigrams[index].count++;
    }
}

void LanguageModel::train() {
    bigrams.clear();
    for (int i = 0; i < static_cast<int>(words.size()) - 1; i++) {
        addBigram(words[i], words[i + 1]);
    }
}

vector<int> LanguageModel::findPredictions(string word) const {
    vector<int> predictions;
    for (int i = 0; i < static_cast<int>(bigrams.size()); i++) {
        if (bigrams[i].first == word) {
            predictions.push_back(i);
        }
    }
    return predictions;
}

string LanguageModel::randomWord() const {
    return words[rand() % words.size()];
}

// Simplified temperature: square, preserve, or flatten the counts.
int LanguageModel::getWeight(int count, int temperature) const {
    if (temperature == 1) {
        return count * count;
    } else if (temperature == 3) {
        return 1;
    }
    return count;
}

string LanguageModel::predict(string word, int temperature) const {
    // AI citation: ChatGPT helped structure weighted random selection here.
    vector<int> predictions = findPredictions(word);
    if (predictions.empty()) {
        return randomWord();
    }
    int total = 0;
    for (int index : predictions) {
        total += getWeight(bigrams[index].count, temperature);
    }
    int choice = rand() % total;
    for (int index : predictions) {
        choice -= getWeight(bigrams[index].count, temperature);
        if (choice < 0) {
            return bigrams[index].second;
        }
    }
    return bigrams[predictions.back()].second;
}

string LanguageModel::generate(string prompt, int temperature) const {
    vector<string> promptWords = splitWords(prompt);
    string current = promptWords.empty() ? randomWord() : promptWords.back();
    string output = prompt;
    for (int i = 0; i < 50; i++) {
        current = predict(current, temperature);
        output += " " + current;
    }
    return output;
}

void LanguageModel::showStats() const {
    cout << "Training words: " << words.size() << endl;
    cout << "Unique bigrams: " << bigrams.size() << endl;
}

int chooseTemperature() {
    // AI citation: ChatGPT assisted with input validation and cin stream cleanup.
    int choice;
    while (true) {
        cout << "\n1. Focused\n2. Balanced\n3. Creative\nTemperature: ";
        if (cin >> choice && choice >= 1 && choice <= 3) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
        if (cin.eof()) {
            return 2;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter 1, 2, or 3.\n";
    }
}

bool saveOutput(string output) {
    // AI citation: ChatGPT helped refine filename suffix handling and append mode.
    string fileName;
    cout << "Enter a file name (without .txt): ";
    getline(cin, fileName);
    if (fileName.empty()) {
        fileName = "output";
    }
    if (fileName.size() < 4 || fileName.substr(fileName.size() - 4) != ".txt") {
        fileName += ".txt";
    }
    ofstream file(fileName, ios::app);
    if (!file) {
        return false;
    }
    file << output << "\n\n";
    file.close();
    return !file.fail();
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    LanguageModel model;
    cout << "=== Small Language Model: Cricket Edition ===\n";
    if (!model.loadCorpus("corpus.txt")) {
        cout << "Could not load corpus.txt with at least 1500 words.\n";
        return 1;
    }
    model.train();
    model.showStats();
    string prompt;
    while (true) {
        cout << "\nEnter a prompt (or quit to exit): ";
        if (!getline(cin, prompt) || prompt == "quit") {
            break;
        }
        if (splitWords(prompt).empty()) {
            cout << "Please enter at least one word.\n";
            continue;
        }
        int temperature = chooseTemperature();
        if (cin.eof()) {
            break;
        }
        string output = model.generate(prompt, temperature);
        cout << "\nGenerated text:\n" << output << endl;
        cout << "\nSave to a text file? (y/n): ";
        string answer;
        if (!getline(cin, answer)) {
            break;
        }
        if (answer == "y" || answer == "Y") {
            if (saveOutput(output)) {
                cout << "Text saved successfully.\n";
            } else {
                cout << "Unable to save the file.\n";
            }
        }
    }
    return 0;
}
