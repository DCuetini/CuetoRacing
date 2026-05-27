#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>

struct ScoreEntry 
{
    std::string name;
    int         score;
    int         level;
};

class ScoreManager 
{
public:
    ScoreManager(const std::string& filename = "puntajes.txt") : file(filename) {
        load();
    }

    void addScore(const std::string& name, int score, int level) {
        entries.push_back({name, score, level});
        std::sort(entries.begin(), entries.end(),
            [](const ScoreEntry& a, const ScoreEntry& b){ return a.score > b.score; });
        if (entries.size() > 10) entries.resize(10);
        save();
    }

    const std::vector<ScoreEntry>& getEntries() const { return entries; }

private:
    std::string             file;
    std::vector<ScoreEntry> entries;

    void save() {
        std::ofstream f(file);
        for (auto& e : entries)
            f << e.name << "," << e.score << "," << e.level << "\n";
    }

    void load() {
        std::ifstream f(file);
        if (!f.is_open()) return;
        std::string line;
        while (std::getline(f, line)) {
            std::istringstream ss(line);
            ScoreEntry e;
            std::string sc, lv;
            if (std::getline(ss, e.name, ',') &&
                std::getline(ss, sc, ',') &&
                std::getline(ss, lv))
            {
                e.score = std::stoi(sc);
                e.level = std::stoi(lv);
                entries.push_back(e);
            }
        }
    }
};
