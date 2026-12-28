// Codeforces Progress Tracker
// Reads a CSV file with the problems you solved, then prints statistics:
// total solved, solved per rating, solved per tag and the average rating.

#include <algorithm>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct SolvedProblem {
    string name;
    int rating;
    vector<string> tags;
};

// Splits one line on a separator.
vector<string> splitLine(const string &line, char separator) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t position = line.find(separator, start);
        if (position == string::npos) {
            parts.push_back(line.substr(start));
            break;
        }
        parts.push_back(line.substr(start, position - start));
        start = position + 1;
    }
    return parts;
}

string trim(const string &text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

string toLower(string text) {
    for (char &c : text) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    return text;
}

// Reads the CSV. The header may list the columns in any order,
// as long as it has name, rating and tags.
bool loadProblems(const string &fileName, vector<SolvedProblem> &problems) {
    ifstream in(fileName);
    if (!in) {
        cout << "Could not open " << fileName << ".\n";
        cout << "Put the file next to the program or pass another file name.\n";
        return false;
    }

    string line;
    if (!getline(in, line)) {
        cout << "The file is empty.\n";
        return false;
    }

    vector<string> header = splitLine(line, ',');
    int nameColumn = -1;
    int ratingColumn = -1;
    int tagsColumn = -1;
    for (size_t i = 0; i < header.size(); ++i) {
        string column = toLower(trim(header[i]));
        if (column == "name" || column == "problem") {
            nameColumn = static_cast<int>(i);
        } else if (column == "rating") {
            ratingColumn = static_cast<int>(i);
        } else if (column == "tags") {
            tagsColumn = static_cast<int>(i);
        }
    }
    if (nameColumn == -1 || ratingColumn == -1 || tagsColumn == -1) {
        cout << "The header must contain name, rating and tags columns.\n";
        return false;
    }

    int skipped = 0;
    while (getline(in, line)) {
        if (trim(line).empty()) {
            continue;
        }

        vector<string> fields = splitLine(line, ',');
        int needed = max(max(nameColumn, ratingColumn), tagsColumn);
        if (static_cast<int>(fields.size()) <= needed) {
            ++skipped;
            continue;
        }

        SolvedProblem problem;
        problem.name = trim(fields[nameColumn]);
        if (problem.name.empty()) {
            ++skipped;
            continue;
        }

        try {
            problem.rating = stoi(trim(fields[ratingColumn]));
        } catch (const exception &) {
            ++skipped;
            continue;
        }

        // Tags are written as "math;greedy" or "math/greedy".
        string tagText = trim(fields[tagsColumn]);
        string current;
        for (char c : tagText) {
            if (c == ';' || c == '/') {
                string tag = trim(current);
                if (!tag.empty()) {
                    problem.tags.push_back(tag);
                }
                current.clear();
            } else {
                current += c;
            }
        }
        string lastTag = trim(current);
        if (!lastTag.empty()) {
            problem.tags.push_back(lastTag);
        }

        problems.push_back(problem);
    }

    if (skipped > 0) {
        cout << "Skipped " << skipped << " line(s) that could not be read.\n";
    }
    return !problems.empty();
}

int main() {
    cout << "Codeforces Progress Tracker\n";
    cout << "===========================\n\n";

    string fileName = "solved.csv";
    cout << "CSV file name [" << fileName << "]: ";
    string answer;
    if (getline(cin, answer) && !trim(answer).empty()) {
        fileName = trim(answer);
    }

    vector<SolvedProblem> problems;
    if (!loadProblems(fileName, problems)) {
        cout << "No problems loaded.\n";
        return 1;
    }

    // Rating statistics (0 means the problem has no rating yet).
    map<int, int> byRating;
    map<string, int> byTag;
    double ratingSum = 0.0;
    int ratedCount = 0;

    for (const SolvedProblem &problem : problems) {
        ++byRating[problem.rating];
        if (problem.rating > 0) {
            ratingSum += problem.rating;
            ++ratedCount;
        }
        for (const string &tag : problem.tags) {
            ++byTag[tag];
        }
    }

    cout << "\nTotal solved: " << problems.size() << "\n";
    if (ratedCount > 0) {
        cout << "Average rating: " << fixed << setprecision(0)
             << (ratingSum / ratedCount) << " (over " << ratedCount << " rated problems)\n";
    } else {
        cout << "Average rating: no rated problems in the file\n";
    }

    cout << "\nSolved per rating\n";
    cout << "-----------------\n";
    int highestCount = 0;
    for (const auto &entry : byRating) {
        highestCount = max(highestCount, entry.second);
    }
    for (const auto &entry : byRating) {
        string label = (entry.first == 0) ? "unrated" : to_string(entry.first);
        int barLength = highestCount > 0 ? (entry.second * 20) / highestCount : 0;
        cout << left << setw(9) << label << right << setw(4) << entry.second << "  "
             << string(barLength, '#') << "\n";
    }

    // Tags from the most solved to the least solved.
    vector<pair<string, int>> tags(byTag.begin(), byTag.end());
    sort(tags.begin(), tags.end(), [](const pair<string, int> &a, const pair<string, int> &b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    cout << "\nSolved per tag\n";
    cout << "--------------\n";
    for (const auto &entry : tags) {
        cout << left << setw(24) << entry.first << right << setw(4) << entry.second << "\n";
    }

    return 0;
}
