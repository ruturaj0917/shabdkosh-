#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <windows.h>

using namespace std;

struct Word {
    string english;
    string meaning;
    bool read = false;
    bool important = false;
};

vector<Word> vocabulary;
int currentIndex = 0;

void setUTF8Console() {
    SetConsoleOutputCP(CP_UTF8);
}

void importCSV(const string& filename) {
    ifstream file(filename);
    string line;
    int imported = 0;

    while (getline(file, line)) {
        stringstream ss(line);
        string eng, mean, readFlag, impFlag;

        getline(ss, eng, ',');
        getline(ss, mean, ',');
        getline(ss, readFlag, ',');
        getline(ss, impFlag, ',');

        if (!eng.empty()) {
            Word w = {
                eng,
                mean,
                (readFlag == "1"),
                (impFlag == "1")
            };
            vocabulary.push_back(w);
            imported++;
        }
    }

    cout << "\nImported " << imported << " words from CSV.\n";
}

void saveToCSV(const string& filename) {
    ofstream file(filename);
    for (const auto& w : vocabulary) {
        file << w.english << ","
             << w.meaning << ","
             << (w.read ? "1" : "0") << ","
             << (w.important ? "1" : "0") << "\n";
    }
    cout << "\nWords saved to " << filename << ".\n";
}

void showNextWords(int count) {
    int shown = 0;
    while (currentIndex < vocabulary.size() && shown < count) {
        Word& w = vocabulary[currentIndex];
        if (!w.read) {
            cout << "\n------------------------\n";
            cout << (w.important ? "* " : "") << "Word: " << w.english << "\n";
            cout << "  Meaning: " << w.meaning << "\n";
            w.read = true;
            shown++;
        }
        currentIndex++;
    }

    if (shown == 0) {
        cout << "\nAll words are already read. Use option 6 to restart reading.\n";
    }
}

void addWord() {
    Word w;
    cout << "\nEnter English word: ";
    getline(cin >> ws, w.english);
    cout << "Enter meaning: ";
    getline(cin, w.meaning);
    w.read = false;
    w.important = false;

    vocabulary.push_back(w);
    saveToCSV("words.csv");
    cout << "Word added and saved.\n";
}

void showStats() {
    int read = 0, imp = 0;
    for (const auto& w : vocabulary) {
        if (w.read) read++;
        if (w.important) imp++;
    }

    cout << "\n------------------------\n";
    cout << "Total words    : " << vocabulary.size() << "\n";
    cout << "Words read     : " << read << "\n";
    cout << "Remaining      : " << (vocabulary.size() - read) << "\n";
    cout << "Important words: " << imp << "\n";
    cout << "------------------------\n";
}

void resetProgress() {
    for (auto& w : vocabulary) {
        w.read = false;
    }
    currentIndex = 0;
    cout << "\nReading progress has been reset.\n";
}

void markImportantWord() {
    string word;
    cout << "\nEnter word to mark/unmark as important: ";
    getline(cin >> ws, word);
    bool found = false;

    for (auto& w : vocabulary) {
        if (w.english == word) {
            w.important = !w.important;
            found = true;
            cout << "Word '" << w.english << "' is now " << (w.important ? "marked" : "unmarked") << " as important.\n";
            saveToCSV("words.csv");
            break;
        }
    }

    if (!found) {
        cout << "Word not found.\n";
    }
}

void quizMode() {
    int score = 0;
    int total = 0;

    cout << "\n===== QUIZ MODE =====\n";
    for (const auto& w : vocabulary) {
        string ans;
        cout << "\nWhat is the meaning of: " << w.english << " ?\n> ";
        getline(cin >> ws, ans);

        if (ans == w.meaning) {
            cout << "Correct!\n";
            score++;
        } else {
            cout << "Wrong. Correct meaning: " << w.meaning << "\n";
        }
        total++;
    }

    cout << "\nYour Score: " << score << " / " << total << "\n";
}

int main() {
    setUTF8Console();
    int choice;

    while (true) {
        cout << "\n=============================\n";
        cout << "         ShabdKosh++\n";
        cout << "=============================\n";
        cout << "1. Show next 5 unread words\n";
        cout << "2. Add a new word manually\n";
        cout << "3. Import from words.csv\n";
        cout << "4. Show vocabulary stats\n";
        cout << "5. Quiz Mode\n";
        cout << "6. Restart Reading (Reset progress)\n";
        cout << "7. Mark/Unmark a word as Important\n";
        cout << "8. Exit\n";
        cout << "-----------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: showNextWords(5); break;
            case 2: addWord(); break;
            case 3: importCSV("words.csv"); break;
            case 4: showStats(); break;
            case 5: quizMode(); break;
            case 6: resetProgress(); break;
            case 7: markImportantWord(); break;
            case 8: saveToCSV("words.csv"); return 0;
            default: cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
