#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

/*
    PassBound Lab - C++ Password Search Engine

    What this program does:
    1. Generates valid passwords using backtracking.
    2. Compares alphabetical search vs heuristic-guided search.
    3. Uses Branch and Bound to keep only the top-K most likely passwords.
    4. Returns a JSON report for the web application.

    This is an educational simulator. The focus is clarity and algorithm study.
*/

struct Rules {
    int length = 4;
    string charset = "abc12";
    bool mustHaveLetter = true;
    bool mustHaveDigit = true;
    bool firstMustBeLetter = true;
    bool noAdjacentEqual = true;
};

struct Candidate {
    int score = 0;
    string password;
};

struct Config {
    Rules rules;
    string targetPassword = "b1a2";
    int topK = 10;
    bool jsonOutput = true;
    unordered_map<char, int> weights;
};

struct Result {
    Rules rules;
    string targetPassword;
    long long searchSpaceUpperBound = 0;
    long long validCandidateCount = 0;
    long long attemptsAlphabetical = 0;
    long long attemptsHeuristic = 0;
    vector<Candidate> topCandidates;
    vector<Candidate> allCandidates;
    vector<string> alphabeticalSequence;
    vector<string> heuristicSequence;
    bool targetInTopK = false;
    string complexityNote;
    string classificationNote;
};

bool isLetter(char c) {
    return std::isalpha(static_cast<unsigned char>(c));
}

bool isDigitChar(char c) {
    return std::isdigit(static_cast<unsigned char>(c));
}

string jsonEscape(const string& text) {
    string out;
    for (char c : text) {
        switch (c) {
            case '\\': out += "\\\\"; break;
            case '"': out += "\\\""; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out += c; break;
        }
    }
    return out;
}

bool isBetterCandidate(const Candidate& a, const Candidate& b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.password < b.password;
}

long long integerPower(long long base, int exponent) {
    long long result = 1;
    for (int i = 0; i < exponent; ++i) {
        result *= base;
    }
    return result;
}

unordered_map<char, int> defaultWeights() {
    return {
        {'a', 9},
        {'1', 8},
        {'b', 7},
        {'2', 6},
        {'c', 4}
    };
}

class PasswordSimulator {
private:
    Rules rules;
    string targetPassword;
    unordered_map<char, int> weights;

    int bestAnyWeight = 0;
    int bestLetterWeight = -1;
    int bestDigitWeight = -1;

public:
    PasswordSimulator(const Rules& inputRules,
                      const string& target,
                      const unordered_map<char, int>& inputWeights)
        : rules(inputRules), targetPassword(target), weights(inputWeights) {
        precomputeBestWeights();
    }

    bool isCompleteValid(const string& password) const {
        if ((int)password.size() != rules.length) {
            return false;
        }

        if (rules.firstMustBeLetter && !isLetter(password.front())) {
            return false;
        }

        bool hasLetter = false;
        bool hasDigit = false;

        for (int i = 0; i < (int)password.size(); ++i) {
            if (isLetter(password[i])) {
                hasLetter = true;
            }
            if (isDigitChar(password[i])) {
                hasDigit = true;
            }
            if (rules.noAdjacentEqual && i > 0 && password[i] == password[i - 1]) {
                return false;
            }
        }

        if (rules.mustHaveLetter && !hasLetter) {
            return false;
        }
        if (rules.mustHaveDigit && !hasDigit) {
            return false;
        }

        return true;
    }

    long long countAlphabeticalAttempts() const {
        string current;
        long long attempts = 0;
        bool found = false;
        backtrackSearch(0, current, false, false, attempts, found, rules.charset);
        return attempts;
    }

    long long countHeuristicAttempts() const {
        string orderedCharset = getCharsetSortedByWeight();
        string current;
        long long attempts = 0;
        bool found = false;
        backtrackSearch(0, current, false, false, attempts, found, orderedCharset);
        return attempts;
    }

    vector<Candidate> getAllCandidatesSorted() const {
        vector<Candidate> candidates;
        string current;
        enumerateAll(0, current, 0, false, false, candidates);
        sort(candidates.begin(), candidates.end(), isBetterCandidate);
        return candidates;
    }

    vector<string> getAlphabeticalAttemptSequence() const {
        return getAttemptSequence(rules.charset);
    }

    vector<string> getHeuristicAttemptSequence() const {
        return getAttemptSequence(getCharsetSortedByWeight());
    }

    vector<Candidate> getTopKCandidates(int topK) const {
        vector<Candidate> topCandidates;
        string orderedCharset = getCharsetSortedByWeight();
        string current;
        branchAndBound(0, current, 0, false, false, topK, topCandidates, orderedCharset);
        sort(topCandidates.begin(), topCandidates.end(), isBetterCandidate);
        return topCandidates;
    }

private:
    int getWeight(char c) const {
        auto it = weights.find(c);
        if (it == weights.end()) {
            return 0;
        }
        return it->second;
    }

    void precomputeBestWeights() {
        for (char c : rules.charset) {
            int weight = getWeight(c);
            bestAnyWeight = max(bestAnyWeight, weight);
            if (isLetter(c)) {
                bestLetterWeight = max(bestLetterWeight, weight);
            }
            if (isDigitChar(c)) {
                bestDigitWeight = max(bestDigitWeight, weight);
            }
        }
    }

    string getCharsetSortedByWeight() const {
        string ordered = rules.charset;
        sort(ordered.begin(), ordered.end(), [&](char a, char b) {
            int wa = getWeight(a);
            int wb = getWeight(b);
            if (wa != wb) {
                return wa > wb;
            }
            return a < b;
        });
        return ordered;
    }

    vector<string> getAttemptSequence(const string& charsetOrder) const {
        vector<string> sequence;
        string current;
        collectAttemptSequence(0, current, false, false, sequence, charsetOrder);
        return sequence;
    }

    bool canStillSatisfyRequirements(int position, bool hasLetter, bool hasDigit) const {
        int remainingSlots = rules.length - position;
        int missingTypes = 0;

        if (rules.mustHaveLetter && !hasLetter) {
            missingTypes++;
        }
        if (rules.mustHaveDigit && !hasDigit) {
            missingTypes++;
        }

        return remainingSlots >= missingTypes;
    }

    void backtrackSearch(int position,
                         string& current,
                         bool hasLetter,
                         bool hasDigit,
                         long long& attempts,
                         bool& found,
                         const string& charsetOrder) const {
        if (found) {
            return;
        }

        if (!canStillSatisfyRequirements(position, hasLetter, hasDigit)) {
            return;
        }

        if (position == rules.length) {
            if (isCompleteValid(current)) {
                attempts++;
                if (current == targetPassword) {
                    found = true;
                }
            }
            return;
        }

        for (char c : charsetOrder) {
            if (position == 0 && rules.firstMustBeLetter && !isLetter(c)) {
                continue;
            }
            if (rules.noAdjacentEqual && !current.empty() && current.back() == c) {
                continue;
            }

            current.push_back(c);
            backtrackSearch(position + 1,
                            current,
                            hasLetter || isLetter(c),
                            hasDigit || isDigitChar(c),
                            attempts,
                            found,
                            charsetOrder);
            current.pop_back();

            if (found) {
                return;
            }
        }
    }

    int optimisticUpperBound(int position, int currentScore, bool hasLetter, bool hasDigit) const {
        int remainingSlots = rules.length - position;
        int upperBound = currentScore;

        if (rules.mustHaveLetter && !hasLetter) {
            if (bestLetterWeight < 0) {
                return -1;
            }
            upperBound += bestLetterWeight;
            remainingSlots--;
        }

        if (rules.mustHaveDigit && !hasDigit) {
            if (bestDigitWeight < 0 || remainingSlots <= 0) {
                return -1;
            }
            upperBound += bestDigitWeight;
            remainingSlots--;
        }

        if (remainingSlots > 0) {
            upperBound += remainingSlots * bestAnyWeight;
        }

        return upperBound;
    }

    void keepBestK(vector<Candidate>& topCandidates, int topK, const Candidate& candidate) const {
        topCandidates.push_back(candidate);
        sort(topCandidates.begin(), topCandidates.end(), isBetterCandidate);
        if ((int)topCandidates.size() > topK) {
            topCandidates.pop_back();
        }
    }

    void branchAndBound(int position,
                        string& current,
                        int currentScore,
                        bool hasLetter,
                        bool hasDigit,
                        int topK,
                        vector<Candidate>& topCandidates,
                        const string& charsetOrder) const {
        if (!canStillSatisfyRequirements(position, hasLetter, hasDigit)) {
            return;
        }

        int upperBound = optimisticUpperBound(position, currentScore, hasLetter, hasDigit);
        if (upperBound < 0) {
            return;
        }

        if ((int)topCandidates.size() == topK && upperBound < topCandidates.back().score) {
            return;
        }

        if (position == rules.length) {
            if (isCompleteValid(current)) {
                keepBestK(topCandidates, topK, Candidate{currentScore, current});
            }
            return;
        }

        for (char c : charsetOrder) {
            if (position == 0 && rules.firstMustBeLetter && !isLetter(c)) {
                continue;
            }
            if (rules.noAdjacentEqual && !current.empty() && current.back() == c) {
                continue;
            }

            current.push_back(c);
            branchAndBound(position + 1,
                           current,
                           currentScore + getWeight(c),
                           hasLetter || isLetter(c),
                           hasDigit || isDigitChar(c),
                           topK,
                           topCandidates,
                           charsetOrder);
            current.pop_back();
        }
    }

    void enumerateAll(int position,
                      string& current,
                      int currentScore,
                      bool hasLetter,
                      bool hasDigit,
                      vector<Candidate>& candidates) const {
        if (!canStillSatisfyRequirements(position, hasLetter, hasDigit)) {
            return;
        }

        if (position == rules.length) {
            if (isCompleteValid(current)) {
                candidates.push_back(Candidate{currentScore, current});
            }
            return;
        }

        for (char c : rules.charset) {
            if (position == 0 && rules.firstMustBeLetter && !isLetter(c)) {
                continue;
            }
            if (rules.noAdjacentEqual && !current.empty() && current.back() == c) {
                continue;
            }

            current.push_back(c);
            enumerateAll(position + 1,
                         current,
                         currentScore + getWeight(c),
                         hasLetter || isLetter(c),
                         hasDigit || isDigitChar(c),
                         candidates);
            current.pop_back();
        }
    }

    void collectAttemptSequence(int position,
                                string& current,
                                bool hasLetter,
                                bool hasDigit,
                                vector<string>& sequence,
                                const string& charsetOrder) const {
        if (!canStillSatisfyRequirements(position, hasLetter, hasDigit)) {
            return;
        }

        if (position == rules.length) {
            if (isCompleteValid(current)) {
                sequence.push_back(current);
            }
            return;
        }

        for (char c : charsetOrder) {
            if (position == 0 && rules.firstMustBeLetter && !isLetter(c)) {
                continue;
            }
            if (rules.noAdjacentEqual && !current.empty() && current.back() == c) {
                continue;
            }

            current.push_back(c);
            collectAttemptSequence(position + 1,
                                   current,
                                   hasLetter || isLetter(c),
                                   hasDigit || isDigitChar(c),
                                   sequence,
                                   charsetOrder);
            current.pop_back();
        }
    }
};

void printUsage(const string& programName) {
    cout << "Usage: " << programName << " [options]\n";
    cout << "  --json\n";
    cout << "  --text\n";
    cout << "  --target PASSWORD\n";
    cout << "  --length N\n";
    cout << "  --charset TEXT\n";
    cout << "  --top-k N\n";
    cout << "  --must-have-letter 0|1\n";
    cout << "  --must-have-digit 0|1\n";
    cout << "  --first-must-be-letter 0|1\n";
    cout << "  --no-adjacent-equal 0|1\n";
    cout << "  --weights a:9,1:8,b:7\n";
}

bool parseBoolFlag(const string& value) {
    if (value == "1" || value == "true" || value == "TRUE") {
        return true;
    }
    if (value == "0" || value == "false" || value == "FALSE") {
        return false;
    }
    throw runtime_error("Boolean flag must be 0/1 or true/false.");
}

unordered_map<char, int> parseWeights(const string& text, const string& charset) {
    unordered_map<char, int> weights = defaultWeights();

    for (char c : charset) {
        if (weights.find(c) == weights.end()) {
            weights[c] = 1;
        }
    }

    if (text.empty()) {
        return weights;
    }

    stringstream ss(text);
    string item;
    while (getline(ss, item, ',')) {
        size_t colon = item.find(':');
        if (colon == string::npos || colon == 0 || colon == item.size() - 1) {
            throw runtime_error("Invalid weights format. Use a:9,1:8,b:7");
        }
        char key = item[0];
        int value = stoi(item.substr(colon + 1));
        weights[key] = value;
    }

    return weights;
}

bool targetUsesOnlyAllowedCharacters(const Rules& rules, const string& targetPassword) {
    for (char c : targetPassword) {
        if (rules.charset.find(c) == string::npos) {
            return false;
        }
    }
    return true;
}

Config parseArguments(int argc, char* argv[]) {
    Config config;
    config.weights = defaultWeights();

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];

        auto readNext = [&](const string& flag) -> string {
            if (i + 1 >= argc) {
                throw runtime_error("Missing value for " + flag);
            }
            ++i;
            return argv[i];
        };

        if (arg == "--json") {
            config.jsonOutput = true;
        } else if (arg == "--text") {
            config.jsonOutput = false;
        } else if (arg == "--target") {
            config.targetPassword = readNext(arg);
        } else if (arg == "--length") {
            config.rules.length = stoi(readNext(arg));
        } else if (arg == "--charset") {
            config.rules.charset = readNext(arg);
        } else if (arg == "--top-k") {
            config.topK = stoi(readNext(arg));
        } else if (arg == "--must-have-letter") {
            config.rules.mustHaveLetter = parseBoolFlag(readNext(arg));
        } else if (arg == "--must-have-digit") {
            config.rules.mustHaveDigit = parseBoolFlag(readNext(arg));
        } else if (arg == "--first-must-be-letter") {
            config.rules.firstMustBeLetter = parseBoolFlag(readNext(arg));
        } else if (arg == "--no-adjacent-equal") {
            config.rules.noAdjacentEqual = parseBoolFlag(readNext(arg));
        } else if (arg == "--weights") {
            config.weights = parseWeights(readNext(arg), config.rules.charset);
        } else if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            exit(0);
        } else {
            throw runtime_error("Unknown argument: " + arg);
        }
    }

    config.weights = parseWeights("", config.rules.charset);

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--weights") {
            if (i + 1 >= argc) {
                throw runtime_error("Missing value for --weights");
            }
            config.weights = parseWeights(argv[i + 1], config.rules.charset);
            break;
        }
    }

    if (config.rules.length <= 0) {
        throw runtime_error("Password length must be positive.");
    }
    if (config.rules.charset.empty()) {
        throw runtime_error("Charset cannot be empty.");
    }
    if (config.topK <= 0) {
        throw runtime_error("Top-K must be positive.");
    }

    return config;
}

Result runSimulation(const Config& config) {
    PasswordSimulator simulator(config.rules, config.targetPassword, config.weights);

    if (!targetUsesOnlyAllowedCharacters(config.rules, config.targetPassword)) {
        throw runtime_error("Target password contains characters outside the configured charset.");
    }
    if (!simulator.isCompleteValid(config.targetPassword)) {
        throw runtime_error("Target password does not satisfy the configured rules.");
    }

    Result result;
    result.rules = config.rules;
    result.targetPassword = config.targetPassword;
    result.searchSpaceUpperBound = integerPower((long long)config.rules.charset.size(), config.rules.length);
    result.allCandidates = simulator.getAllCandidatesSorted();
    result.alphabeticalSequence = simulator.getAlphabeticalAttemptSequence();
    result.heuristicSequence = simulator.getHeuristicAttemptSequence();
    result.validCandidateCount = (long long)result.allCandidates.size();
    result.attemptsAlphabetical = simulator.countAlphabeticalAttempts();
    result.attemptsHeuristic = simulator.countHeuristicAttempts();
    result.topCandidates = simulator.getTopKCandidates(config.topK);

    for (const auto& candidate : result.topCandidates) {
        if (candidate.password == config.targetPassword) {
            result.targetInTopK = true;
            break;
        }
    }

    result.complexityNote =
        "Worst-case search is exponential because the engine may need to explore combinations proportional to charset_size^length. "
        "Branch and Bound improves practical performance by pruning weak branches, but it does not change the worst-case class to polynomial.";

    result.classificationNote =
        "This simulator is best described as a constrained combinatorial search problem. The implementation uses backtracking, heuristic ordering, "
        "and Branch and Bound. It is appropriate to discuss it in relation to NP-style decision problems, but this exact implementation is not a formal NP-completeness proof.";

    return result;
}

void printJson(const Result& result) {
    cout << "{\n";
    cout << "  \"rules\": {\n";
    cout << "    \"length\": " << result.rules.length << ",\n";
    cout << "    \"charset\": \"" << jsonEscape(result.rules.charset) << "\",\n";
    cout << "    \"mustHaveLetter\": " << (result.rules.mustHaveLetter ? "true" : "false") << ",\n";
    cout << "    \"mustHaveDigit\": " << (result.rules.mustHaveDigit ? "true" : "false") << ",\n";
    cout << "    \"firstMustBeLetter\": " << (result.rules.firstMustBeLetter ? "true" : "false") << ",\n";
    cout << "    \"noAdjacentEqual\": " << (result.rules.noAdjacentEqual ? "true" : "false") << "\n";
    cout << "  },\n";
    cout << "  \"targetPassword\": \"" << jsonEscape(result.targetPassword) << "\",\n";
    cout << "  \"searchSpaceUpperBound\": " << result.searchSpaceUpperBound << ",\n";
    cout << "  \"validCandidateCount\": " << result.validCandidateCount << ",\n";
    cout << "  \"attemptsAlphabetical\": " << result.attemptsAlphabetical << ",\n";
    cout << "  \"attemptsHeuristic\": " << result.attemptsHeuristic << ",\n";
    cout << "  \"targetInTopK\": " << (result.targetInTopK ? "true" : "false") << ",\n";
    cout << "  \"complexityNote\": \"" << jsonEscape(result.complexityNote) << "\",\n";
    cout << "  \"classificationNote\": \"" << jsonEscape(result.classificationNote) << "\",\n";

    cout << "  \"topCandidates\": [\n";
    for (size_t i = 0; i < result.topCandidates.size(); ++i) {
        const Candidate& c = result.topCandidates[i];
        cout << "    {\"rank\": " << (i + 1)
             << ", \"password\": \"" << jsonEscape(c.password)
             << "\", \"score\": " << c.score << "}";
        if (i + 1 < result.topCandidates.size()) {
            cout << ",";
        }
        cout << "\n";
    }
    cout << "  ],\n";

    cout << "  \"alphabeticalSequence\": [\n";
    for (size_t i = 0; i < result.alphabeticalSequence.size(); ++i) {
        cout << "    \"" << jsonEscape(result.alphabeticalSequence[i]) << "\"";
        if (i + 1 < result.alphabeticalSequence.size()) {
            cout << ",";
        }
        cout << "\n";
    }
    cout << "  ],\n";

    cout << "  \"heuristicSequence\": [\n";
    for (size_t i = 0; i < result.heuristicSequence.size(); ++i) {
        cout << "    \"" << jsonEscape(result.heuristicSequence[i]) << "\"";
        if (i + 1 < result.heuristicSequence.size()) {
            cout << ",";
        }
        cout << "\n";
    }
    cout << "  ],\n";

    cout << "  \"allCandidates\": [\n";
    for (size_t i = 0; i < result.allCandidates.size(); ++i) {
        const Candidate& c = result.allCandidates[i];
        cout << "    {\"rank\": " << (i + 1)
             << ", \"password\": \"" << jsonEscape(c.password)
             << "\", \"score\": " << c.score << "}";
        if (i + 1 < result.allCandidates.size()) {
            cout << ",";
        }
        cout << "\n";
    }
    cout << "  ]\n";
    cout << "}\n";
}

void printText(const Result& result) {
    cout << "Target password: " << result.targetPassword << "\n\n";
    cout << "Alphabetical attempts: " << result.attemptsAlphabetical << "\n";
    cout << "Heuristic attempts: " << result.attemptsHeuristic << "\n";
    cout << "Search-space upper bound: " << result.searchSpaceUpperBound << "\n";
    cout << "Valid candidates: " << result.validCandidateCount << "\n\n";
    cout << "Top candidates:\n";
    for (size_t i = 0; i < result.topCandidates.size(); ++i) {
        cout << i + 1 << ". " << result.topCandidates[i].password
             << " (score = " << result.topCandidates[i].score << ")\n";
    }
    cout << "\nTarget in Top-K: " << (result.targetInTopK ? "YES" : "NO") << "\n";
    cout << "\nComplexity note: " << result.complexityNote << "\n";
    cout << "Classification note: " << result.classificationNote << "\n";
}

int main(int argc, char* argv[]) {
    try {
        Config config = parseArguments(argc, argv);
        Result result = runSimulation(config);

        if (config.jsonOutput) {
            printJson(result);
        } else {
            printText(result);
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
