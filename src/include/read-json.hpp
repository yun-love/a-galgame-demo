#pragma once
#include "../include/json.hpp"
#include <fstream>
#include <vector>
#include <string>

void LoadStory(const char* path);

struct DialogueEntry {
    std::string name;
    std::string text;
};

inline std::vector<DialogueEntry> g_Script;
inline int g_CurrentLine = 0;