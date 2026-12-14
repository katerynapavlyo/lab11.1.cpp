#pragma once

#include <string>

class TFraction {
private:
    static constexpr int kScale = 100;
    long long _whole;
    int _frac;

    static void _validate(long long whole, int frac);
    void _normalize();

public:
    TFraction(long long whole = 0, int frac = 0);

    long long getWhole() const;
    int getFrac() const;
    void setWhole(long long whole);
    void setFrac(int frac);
    void set(long long whole, int frac);

    void add(long long whole, int frac);
    void sub(long long whole, int frac);

    std::string toString() const;
};