#include "include/read-json.hpp"
using json = nlohmann::json; // 这里是引入nlohmann的命名空间，方便打字，当然必须在没有相同函数的情况下。



void LoadStory(const char* path) { // 这是导入json文件的函数
    try {
        std::ifstream f(path);
        if (!f.is_open()) {
            printf("Error: Could not open script file %s\n", path);
            return;
        }
        json data = json::parse(f);
        
        g_Script.clear(); // 清空旧数据
        for (auto& item : data["dialogues"]) {
            g_Script.push_back({ 
                item.value("name", "???"), 
                item.value("text", "...") 
            });
        }
        printf("Loaded %zu dialogue lines.\n", g_Script.size());
    } catch (json::parse_error& e) {
        printf("JSON Parse Error: %s\n", e.what());
    }
}

