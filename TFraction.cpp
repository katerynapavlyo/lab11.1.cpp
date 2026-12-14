#include "TFraction.hpp"

#include <sstream>
#include <stdexcept>

void TFraction::_validate(long long whole, int frac) {
    if (frac < 0 || frac >= kScale) {
        throw std::invalid_argument("Fractional part must be in [0, 99]");
    }
    if (whole < 0 && frac > 0) {
        throw std::invalid_argument("Negative number must have zero fractional part in set/ctor");
    }
}

void TFraction::_normalize() {
    while (_frac >= kScale) {
        _frac -= kScale;
        ++_whole;
    }
    while (_frac < 0) {
        _frac += kScale;
        --_whole;
    }
}

TFraction::TFraction(long long whole, int frac) : _whole{whole}, _frac{frac} {
    _validate(whole, frac);
}

long long TFraction::getWhole() const {
    return _whole;
}

int TFraction::getFrac() const {
    return _frac;
}

void TFraction::setWhole(long long whole) {
    _validate(whole, _frac);
    _whole = whole;
}

void TFraction::setFrac(int frac) {
    _validate(_whole, frac);
    _frac = frac;
}

void TFraction::set(long long whole, int frac) {
    _validate(whole, frac);
    _whole = whole;
    _frac = frac;
}

void TFraction::add(long long whole, int frac) {
    long long nextWhole = _whole + whole;
    int nextFrac = _frac + frac;
    if (nextFrac >= kScale) {
        nextFrac -= kScale;
        ++nextWhole;
    }
    while (nextFrac < 0) {
        nextFrac += kScale;
        --nextWhole;
    }
    _whole = nextWhole;
    _frac = nextFrac;
}

void TFraction::sub(long long whole, int frac) {
    long long nextWhole = _whole - whole;
    int nextFrac = _frac - frac;
    while (nextFrac < 0) {
        nextFrac += kScale;
        --nextWhole;
    }
    while (nextFrac >= kScale) {
        nextFrac -= kScale;
        ++nextWhole;
    }
    _whole = nextWhole;
    _frac = nextFrac;
}

std::string TFraction::toString() const {
    std::ostringstream out;
    long long absWhole = _whole < 0 ? -_whole : _whole;
    if (_whole < 0 || (_whole == 0 && _frac < 0)) {
        out << '-';
    }
    int absFrac = _frac < 0 ? -_frac : _frac;
    out << absWhole << '.';
    if (absFrac < 10) {
        out << '0';
    }
    out << absFrac;
    return out.str();
}