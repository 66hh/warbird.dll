#include "dump.h"
#include <fstream>
#include <map>
#include <string>
#include <cctype>

namespace Warbird {

    static std::string SanitizeFilename(const char* name) {
        std::string result;
        for (const char* p = name; *p; ++p) {
            if (std::isalnum(static_cast<unsigned char>(*p)) || *p == '-' || *p == '_') {
                result += *p;
            } else {
                result += '_';
            }
        }
        return result.empty() ? "unknown" : result;
    }

    void DumpFuncCfgToDot(const tagFUNC* pFunc, const char* funcName) {
        if (pFunc == nullptr || pFunc->flowGraph == nullptr) {
            return;
        }

        const tagFLOWGRAPH* graph = pFunc->flowGraph;
        std::string filename = SanitizeFilename(funcName) + ".dot";
        std::ofstream dot(filename);
        if (!dot.is_open()) {
            return;
        }

        dot << "digraph CFG {\n";
        dot << "    node [shape=box];\n";

        std::map<const tagBLOCK*, int> blockId;
        int id = 0;
        for (const tagBLOCK* block = graph->head; block != nullptr; block = block->next) {
            blockId[block] = id++;
        }

        for (const auto& pair : blockId) {
            dot << "    block_" << pair.second << " [label=\"Block " << pair.second << "\"];\n";
        }

        for (const tagBLOCK* block = graph->head; block != nullptr; block = block->next) {
            for (const tagARC* arc = block->succList; arc != nullptr; arc = arc->nextSucc) {
                auto itSrc = blockId.find(arc->source);
                auto itSink = blockId.find(arc->sink);
                if (itSrc != blockId.end() && itSink != blockId.end()) {
                    dot << "    block_" << itSrc->second << " -> block_" << itSink->second << ";\n";
                }
            }
        }

        dot << "}\n";
        dot.close();
    }

} // namespace Warbird
