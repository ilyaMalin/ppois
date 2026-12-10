#include "../../include/graph/incidentEdgeIterator.hpp"

template <typename T, bool isConst>
incidentEdgeIterator<T, isConst>::incidentEdgeIterator() : _origin(), _neighbors(nullptr), _setIt() {}

template <typename T, bool isConst>
incidentEdgeIterator<T, isConst>::incidentEdgeIterator(const T &origin, const set_type *neighbors, base_set_iterator setIt)
    : _origin(origin), _neighbors(neighbors), _setIt(setIt) {}

template <typename T, bool isConst>
template <bool otherConst, typename>
incidentEdgeIterator<T, isConst>::incidentEdgeIterator(const incidentEdgeIterator<T, otherConst> &other)
    : _origin(other._origin), _neighbors(other._neighbors), _setIt(other._setIt) {}

template <typename T, bool isConst>
typename incidentEdgeIterator<T, isConst>::reference incidentEdgeIterator<T, isConst>::operator*() const
{
    if (_neighbors == nullptr || _setIt == _neighbors->end())
    {
        throw std::out_of_range("Cannot dereference end or uninitialized incidentEdgeIterator");
    }

    return std::make_pair(_origin, *_setIt);
}

template <typename T, bool isConst>
typename incidentEdgeIterator<T, isConst>::pointer incidentEdgeIterator<T, isConst>::operator->() const
{
    return arrow_proxy{**this};
}

template <typename T, bool isConst>
incidentEdgeIterator<T, isConst> &incidentEdgeIterator<T, isConst>::operator++()
{
    if (_neighbors == nullptr || _setIt == _neighbors->end())
    {
        throw std::out_of_range("Cannot increment end or uninitialized incidentEdgeIterator");
    }

    ++_setIt;
    return *this;
}

template <typename T, bool isConst>
incidentEdgeIterator<T, isConst> incidentEdgeIterator<T, isConst>::operator++(int)
{
    incidentEdgeIterator<T, isConst> temp = *this;
    ++(*this);
    return temp;
}

template <typename T, bool isConst>
incidentEdgeIterator<T, isConst> &incidentEdgeIterator<T, isConst>::operator--()
{
    if (_neighbors == nullptr || _setIt == _neighbors->begin())
    {
        throw std::out_of_range("Cannot decrement begin or uninitialized incidentEdgeIterator");
    }

    --_setIt;
    return *this;
}

template <typename T, bool isConst>
incidentEdgeIterator<T, isConst> incidentEdgeIterator<T, isConst>::operator--(int)
{
    incidentEdgeIterator<T, isConst> temp = *this;
    --(*this);
    return temp;
}

template <typename T, bool isConst>
template <bool otherConst>
bool incidentEdgeIterator<T, isConst>::operator==(const incidentEdgeIterator<T, otherConst> &other) const
{
    return _neighbors == other._neighbors && _setIt == other._setIt;
}

template <typename T, bool isConst>
template <bool otherConst>
bool incidentEdgeIterator<T, isConst>::operator!=(const incidentEdgeIterator<T, otherConst> &other) const
{
    return !(*this == other);
}