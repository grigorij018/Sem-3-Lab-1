#ifndef STRING_FREQUENCY_ANALYZER_H
#define STRING_FREQUENCY_ANALYZER_H

#include "LazySequence.h"
#include "Streams.h"
#include <string>
#include <unordered_map>

class StringFrequencyAnalyzer {
private:
    std::unordered_map<std::string, int> frequency_map;
    int substring_length;

public:
    StringFrequencyAnalyzer(int length = 1) : substring_length(length) {}

    void AnalyzeFromLazySequence(LazySequence<char>* char_sequence, int max_elements = 1000) {
        frequency_map.clear();
        
        std::string buffer;
        for (int i = 0; i < max_elements; i++) {
            try {
                char c = char_sequence->Get(i);
                buffer += c;
                
                if (buffer.length() >= substring_length) {
                    for (size_t j = 0; j <= buffer.length() - substring_length; j++) {
                        std::string substring = buffer.substr(j, substring_length);
                        frequency_map[substring]++;
                    }
                    buffer = buffer.substr(1);
                }
            } catch (const std::exception&) {
                break;
            }
        }
    }

    void AnalyzeFromStream(ReadOnlyStream<char>* stream, int max_elements = 1000) {
        frequency_map.clear();
        
        std::string buffer;
        int count = 0;
        while (!stream->IsEndOfStream() && count < max_elements) {
            try {
                char c = stream->Read();
                buffer += c;
                count++;
                
                if (buffer.length() >= substring_length) {
                    for (size_t j = 0; j <= buffer.length() - substring_length; j++) {
                        std::string substring = buffer.substr(j, substring_length);
                        frequency_map[substring]++;
                    }
                    buffer = buffer.substr(1);
                }
            } catch (const std::exception&) {
                break;
            }
        }
    }

    int GetFrequency(const std::string& substring) const {
        auto it = frequency_map.find(substring);
        return it != frequency_map.end() ? it->second : 0;
    }

    const std::unordered_map<std::string, int>& GetAllFrequencies() const {
        return frequency_map;
    }

    std::vector<std::pair<std::string, int>> GetTopFrequencies(int top_count = 10) const {
        std::vector<std::pair<std::string, int>> sorted(frequency_map.begin(), frequency_map.end());
        std::sort(sorted.begin(), sorted.end(), 
            [](const auto& a, const auto& b) { return a.second > b.second; });
        
        if (top_count < sorted.size()) {
            sorted.resize(top_count);
        }
        return sorted;
    }
};

#endif