#ifndef VERTEXITERATOR_TPP

#define VERTEXITERATOR_TPP
#include "../../include/graph/vertexIterator.hpp"

template <typename T, bool isConst>
vertexIterator<T, isConst>::vertexIterator() : _container(nullptr), _iterator() {}

template <typename T, bool isConst>
vertexIterator<T, isConst>::vertexIterator(container_ptr container, base_iterator baseIt)
    : _container(container), _iterator(baseIt) {}

template <typename T, bool isConst>
template <bool otherConst, typename>
vertexIterator<T, isConst>::vertexIterator(const vertexIterator<T, otherConst> &other)
    : _container(other._container), _iterator(other._iterator) {}

template <typename T, bool isConst>
typename vertexIterator<T, isConst>::base_iterator vertexIterator<T, isConst>::getBaseIterator() const
{
    return _iterator;
}

template <typename T, bool isConst>
typename vertexIterator<T, isConst>::reference vertexIterator<T, isConst>::operator*() const
{
    if (_container == nullptr || _iterator == _container->end())
    {
        throw std::out_of_range("Cannot dereference end or uninitialized vertexIterator");
    }

    return _iterator->first;
}

template <typename T, bool isConst>
typename vertexIterator<T, isConst>::pointer vertexIterator<T, isConst>::operator->() const
{
    if (_container == nullptr || _iterator == _container->end())
    {
        throw std::out_of_range("Cannot dereference end or uninitialized vertexIterator");
    }

    return &(_iterator->first);
}

template <typename T, bool isConst>
vertexIterator<T, isConst> &vertexIterator<T, isConst>::operator++()
{
    if (_container == nullptr || _iterator == _container->end())
    {
        throw std::out_of_range("Cannot increment end or uninitialized vertexIterator");
    }

    ++_iterator;
    return *this;
}

template <typename T, bool isConst>
vertexIterator<T, isConst> vertexIterator<T, isConst>::operator++(int)
{
    vertexIterator<T, isConst> temp = *this;
    ++(*this);
    return temp;
}

template <typename T, bool isConst>
vertexIterator<T, isConst> &vertexIterator<T, isConst>::operator--()
{
    if (_container == nullptr || _iterator == _container->begin())
    {
        throw std::out_of_range("Cannot decrement begin or uninitialized vertexIterator");
    }

    --_iterator;
    return *this;
}

template <typename T, bool isConst>
vertexIterator<T, isConst> vertexIterator<T, isConst>::operator--(int)
{
    vertexIterator<T, isConst> temp = *this;
    --(*this);
    return temp;
}

template <typename T, bool isConst>
template <bool otherConst>
bool vertexIterator<T, isConst>::operator==(const vertexIterator<T, otherConst> &other) const
{
    return _container == other._container && _iterator == other._iterator;
}

template <typename T, bool isConst>
template <bool otherConst>
bool vertexIterator<T, isConst>::operator!=(const vertexIterator<T, otherConst> &other) const
{
    return !(*this == other);
}

#endif