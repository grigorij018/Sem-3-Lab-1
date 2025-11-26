#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <stdexcept>

class IndexOutOfRange : public std::exception {
public:
    const char* what() const noexcept override {
        return "Index out of range.";
    }
};

class EndOfStream : public std::exception {
public:
    const char* what() const noexcept override {
        return "End of stream reached.";
    }
};

class StreamNotOpen : public std::exception {
public:
    const char* what() const noexcept override {
        return "Stream is not open.";
    }
};

#endif 