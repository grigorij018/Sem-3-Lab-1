#ifndef CARDINAL_H
#define CARDINAL_H

#include <stdexcept>

class Cardinal {
private:
    size_t finite_value;
    bool is_infinite;

public:
    Cardinal() : finite_value(0), is_infinite(false) {}
    explicit Cardinal(size_t value) : finite_value(value), is_infinite(false) {}
    explicit Cardinal(bool infinite) : finite_value(0), is_infinite(infinite) {}
    
    static Cardinal Zero() { return Cardinal(size_t(0)); }
    static Cardinal One() { return Cardinal(size_t(1)); }
    static Cardinal Infinite() { return Cardinal(true); }
    
    bool IsInfinite() const { return is_infinite; }
    size_t GetFiniteValue() const { 
        if (is_infinite) throw std::runtime_error("Cannot get finite value of infinite cardinal");
        return finite_value; 
    }
    
    Cardinal operator+(const Cardinal& other) const {
        if (is_infinite || other.is_infinite) return Cardinal(true);
        return Cardinal(finite_value + other.finite_value);
    }
    
    bool operator==(const Cardinal& other) const {
        if (is_infinite && other.is_infinite) return true;
        if (is_infinite != other.is_infinite) return false;
        return finite_value == other.finite_value;
    }
    
    bool operator!=(const Cardinal& other) const {
        return !(*this == other);
    }
};

#endif