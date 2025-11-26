#ifndef SEQUENCE_SEARCH_H
#define SEQUENCE_SEARCH_H

#include "LazySequence.h"
#include "Streams.h"
#include <vector>
#include <string>
#include <algorithm>

template<typename T>
class SequenceSearch {
private:
    std::vector<int> search_positions;
    T search_value;
    int occurrences;
    bool case_sensitive;

public:
    SequenceSearch() : occurrences(0), case_sensitive(true) {}

    void SearchInLazySequence(LazySequence<T>* sequence, T value, int max_elements = 1000) {
        search_value = value;
        search_positions.clear();
        occurrences = 0;

        for (int i = 0; i < max_elements; i++) {
            try {
                T current_value = sequence->Get(i);
                if (IsEqual(current_value, value)) {
                    search_positions.push_back(i);
                    occurrences++;
                }
            } catch (const std::exception&) {
                break;
            }
        }
    }

    void SearchInStream(ReadOnlyStream<T>* stream, T value, int max_elements = 1000) {
        search_value = value;
        search_positions.clear();
        occurrences = 0;

        int count = 0;
        while (!stream->IsEndOfStream() && count < max_elements) {
            try {
                T current_value = stream->Read();
                if (IsEqual(current_value, value)) {
                    search_positions.push_back(count);
                    occurrences++;
                }
                count++;
            } catch (const std::exception&) {
                break;
            }
        }
    }

    void SearchSubsequence(LazySequence<T>* sequence, const std::vector<T>& subsequence, int max_elements = 1000) {
        search_positions.clear();
        occurrences = 0;

        std::vector<T> buffer;
        for (int i = 0; i < max_elements; i++) {
            try {
                T current_value = sequence->Get(i);
                buffer.push_back(current_value);

                if (buffer.size() >= subsequence.size()) {
                    bool found = true;
                    for (size_t j = 0; j < subsequence.size(); j++) {
                        if (!IsEqual(buffer[buffer.size() - subsequence.size() + j], subsequence[j])) {
                            found = false;
                            break;
                        }
                    }
                    if (found) {
                        search_positions.push_back(i - subsequence.size() + 1);
                        occurrences++;
                    }
                }
            } catch (const std::exception&) {
                break;
            }
        }
    }

    const std::vector<int>& GetPositions() const { return search_positions; }
    int GetOccurrences() const { return occurrences; }
    T GetSearchValue() const { return search_value; }
    void SetCaseSensitive(bool sensitive) { case_sensitive = sensitive; }

private:
    bool IsEqual(const T& a, const T& b) const {
        if constexpr (std::is_same_v<T, char> || std::is_same_v<T, std::string>) {
            if (!case_sensitive) {
                if constexpr (std::is_same_v<T, char>) {
                    return std::tolower(a) == std::tolower(b);
                } else {
                    std::string lower_a = a;
                    std::string lower_b = b;
                    std::transform(lower_a.begin(), lower_a.end(), lower_a.begin(), ::tolower);
                    std::transform(lower_b.begin(), lower_b.end(), lower_b.begin(), ::tolower);
                    return lower_a == lower_b;
                }
            }
        }
        return a == b;
    }
};

#endif