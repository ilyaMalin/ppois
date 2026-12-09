#ifndef ADJACENTVERTEXITERATOR_TPP

#define ADJACENTVERTEXITERATOR_TPP
#include "../../include/graph/adjacentVertexIterator.hpp"

template <typename T, bool isConst>
adjacentVertexIterator<T, isConst>::adjacentVertexIterator() : _neighbors(nullptr), _setIt() {}

template <typename T, bool isConst>
adjacentVertexIterator<T, isConst>::adjacentVertexIterator(const set_type *neighbors, base_set_iterator setIt)
    : _neighbors(neighbors), _setIt(setIt) {}

template <typename T, bool isConst>
template <bool otherConst, typename>
adjacentVertexIterator<T, isConst>::adjacentVertexIterator(const adjacentVertexIterator<T, otherConst> &other)
    : _neighbors(other._neighbors), _setIt(other._setIt) {}

template <typename T, bool isConst>
typename adjacentVertexIterator<T, isConst>::reference adjacentVertexIterator<T, isConst>::operator*() const
{
    if (_neighbors == nullptr || _setIt == _neighbors->end())
    {
        throw std::out_of_range("Cannot dereference end or uninitialized adjacentVertexIterator");
    }

    return *_setIt;
}

template <typename T, bool isConst>
typename adjacentVertexIterator<T, isConst>::pointer adjacentVertexIterator<T, isConst>::operator->() const
{
    if (_neighbors == nullptr || _setIt == _neighbors->end())
    {
        throw std::out_of_range("Cannot dereference end or uninitialized adjacentVertexIterator");
    }

    return &(*_setIt);
}

template <typename T, bool isConst>
adjacentVertexIterator<T, isConst> &adjacentVertexIterator<T, isConst>::operator++()
{
    if (_neighbors == nullptr || _setIt == _neighbors->end())
    {
        throw std::out_of_range("Cannot increment end or uninitialized adjacentVertexIterator");
    }

    ++_setIt;
    return *this;
}

template <typename T, bool isConst>
adjacentVertexIterator<T, isConst> adjacentVertexIterator<T, isConst>::operator++(int)
{
    adjacentVertexIterator<T, isConst> temp = *this;
    ++(*this);
    return temp;
}

template <typename T, bool isConst>
adjacentVertexIterator<T, isConst> &adjacentVertexIterator<T, isConst>::operator--()
{
    if (_neighbors == nullptr || _setIt == _neighbors->begin())
    {
        throw std::out_of_range("Cannot decrement begin or uninitialized adjacentVertexIterator");
    }

    --_setIt;
    return *this;
}

template <typename T, bool isConst>
adjacentVertexIterator<T, isConst> adjacentVertexIterator<T, isConst>::operator--(int)
{
    adjacentVertexIterator<T, isConst> temp = *this;
    --(*this);
    return temp;
}

template <typename T, bool isConst>
template <bool otherConst>
bool adjacentVertexIterator<T, isConst>::operator==(const adjacentVertexIterator<T, otherConst> &other) const
{
    return _neighbors == other._neighbors && _setIt == other._setIt;
}

template <typename T, bool isConst>
template <bool otherConst>
bool adjacentVertexIterator<T, isConst>::operator!=(const adjacentVertexIterator<T, otherConst> &other) const
{
    return !(*this == other);
}

#endif