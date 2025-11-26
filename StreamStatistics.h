#ifndef STREAM_STATISTICS_H
#define STREAM_STATISTICS_H

#include "LazySequence.h"
#include "Streams.h"
#include <cmath>
#include <vector>
#include <algorithm>

template<typename T>
class StreamStatistics {
private:
    int count;
    T sum;
    T sum_squares;
    T min_value;
    T max_value;
    std::vector<T> recent_samples; 

public:
    StreamStatistics() : count(0), sum(0), sum_squares(0), min_value(0), max_value(0) {}

    void Update(T value) {
        count++;
        sum += value;
        sum_squares += value * value;
        
        if (count == 1) {
            min_value = max_value = value;
        } else {
            min_value = std::min(min_value, value);
            max_value = std::max(max_value, value);
        }

        recent_samples.push_back(value);
        if (recent_samples.size() > 1000) {
            recent_samples.erase(recent_samples.begin());
        }
    }

    void AnalyzeFromLazySequence(LazySequence<T>* sequence, int max_elements = 1000) {
        Reset();
        for (int i = 0; i < max_elements; i++) {
            try {
                T value = sequence->Get(i);
                Update(value);
            } catch (const std::exception&) {
                break;
            }
        }
    }

    void AnalyzeFromStream(ReadOnlyStream<T>* stream, int max_elements = 1000) {
        Reset();
        int count = 0;
        while (!stream->IsEndOfStream() && count < max_elements) {
            try {
                T value = stream->Read();
                Update(value);
                count++;
            } catch (const std::exception&) {
                break;
            }
        }
    }

    
    int GetCount() const { return count; }
    T GetSum() const { return sum; }
    T GetMin() const { return min_value; }
    T GetMax() const { return max_value; }
    
    double GetMean() const { 
        return count > 0 ? static_cast<double>(sum) / count : 0.0; 
    }
    
    double GetVariance() const {
        if (count <= 1) return 0.0;
        double mean = GetMean();
        return (sum_squares - 2 * mean * sum + count * mean * mean) / (count - 1);
    }
    
    double GetStandardDeviation() const {
        return std::sqrt(GetVariance());
    }

    double GetMedian() const {
        if (recent_samples.empty()) return 0.0;
        
        std::vector<T> sorted = recent_samples;
        std::sort(sorted.begin(), sorted.end());
        
        size_t n = sorted.size();
        if (n % 2 == 0) {
            return (sorted[n/2 - 1] + sorted[n/2]) / 2.0;
        } else {
            return sorted[n/2];
        }
    }

    T GetMode() const {
        if (recent_samples.empty()) return T();
        
        std::unordered_map<T, int> freq;
        for (const auto& val : recent_samples) {
            freq[val]++;
        }
        
        return std::max_element(freq.begin(), freq.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; })->first;
    }

    void Reset() {
        count = 0;
        sum = T();
        sum_squares = T();
        min_value = T();
        max_value = T();
        recent_samples.clear();
    }
};

#endif