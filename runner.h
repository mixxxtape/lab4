#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <chrono>
#include "multifield.h"

enum class CmdType { Read, Write, String };

struct Cmd {
    CmdType type;
    int idx;  
    int val;
};

inline std::vector<Cmd> loadCommands(const std::string& filename) {
    std::vector<Cmd> cmds;
    std::ifstream f(filename);
    std::string line;
    while (std::getline(f, line)) {
        std::istringstream ss(line);
        std::string cmd;
        if (!(ss >> cmd)) continue;
        if (cmd == "read") {
            int idx;
            ss >> idx;
            cmds.push_back(Cmd{ CmdType::Read, idx, 0 });
        }
        else if (cmd == "write") {
            int idx, val;
            ss >> idx >> val;
            cmds.push_back(Cmd{ CmdType::Write, idx, val });
        }
        else if (cmd == "string") {
            cmds.push_back(Cmd{ CmdType::String, -1, 0 });
        }
    }
    return cmds;
}

inline long long runCommands(MultiField& mf, const std::vector<Cmd>& cmds) {
    using namespace std::chrono;
    auto start = high_resolution_clock::now();

    for (const auto& c : cmds) {
        switch (c.type) {
        case CmdType::Read:
            mf.read(c.idx);
            break;
        case CmdType::Write:
            mf.write(c.idx, c.val);
            break;
        case CmdType::String:
        { volatile auto tmp = static_cast<std::string>(mf); (void)tmp; } 
        break;
        }
    }

    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}
