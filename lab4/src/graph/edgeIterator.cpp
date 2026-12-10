#include "../../include/graph/edgeIterator.hpp"

template <typename T, bool isConst>
edgeIterator<T, isConst>::edgeIterator() : _container(nullptr), _mapIt(), _setIt() {}

template <typename T, bool isConst>
edgeIterator<T, isConst>::edgeIterator(container_ptr container, base_map_iterator mapIt, base_set_iterator setIt, bool skipInvalid)
    : _container(container), _mapIt(mapIt), _setIt(setIt)
{
    if (skipInvalid && _container != nullptr)
    {
        advanceToValid();
    }
}

template <typename T, bool isConst>
template <bool otherConst, typename>
edgeIterator<T, isConst>::edgeIterator(const edgeIterator<T, otherConst> &other)
    : _container(other._container), _mapIt(other._mapIt), _setIt(other._setIt) {}

template <typename T, bool isConst>
void edgeIterator<T, isConst>::advanceToValid()
{
    while (_mapIt != _container->end())
    {
        while (_setIt != _mapIt->second.end() && *_setIt < _mapIt->first)
        {
            ++_setIt;
        }

        if (_setIt != _mapIt->second.end())
        {
            return;
        }

        ++_mapIt;
        if (_mapIt != _container->end())
        {
            _setIt = _mapIt->second.begin();
        }
    }
}

template <typename T, bool isConst>
typename edgeIterator<T, isConst>::reference edgeIterator<T, isConst>::operator*() const
{
    if (_container == nullptr || _mapIt == _container->end() || _setIt == _mapIt->second.end())
    {
        throw std::out_of_range("Cannot dereference end or uninitialized edgeIterator");
    }

    return std::make_pair(_mapIt->first, *_setIt);
}

template <typename T, bool isConst>
typename edgeIterator<T, isConst>::pointer edgeIterator<T, isConst>::operator->() const
{
    return arrow_proxy{**this};
}

template <typename T, bool isConst>
edgeIterator<T, isConst> &edgeIterator<T, isConst>::operator++()
{
    if (_container == nullptr || _mapIt == _container->end())
    {
        throw std::out_of_range("Cannot increment end or uninitialized edgeIterator");
    }

    ++_setIt;
    advanceToValid();
    return *this;
}

template <typename T, bool isConst>
edgeIterator<T, isConst> edgeIterator<T, isConst>::operator++(int)
{
    edgeIterator<T, isConst> temp = *this;
    ++(*this);
    return temp;
}

template <typename T, bool isConst>
edgeIterator<T, isConst> &edgeIterator<T, isConst>::operator--()
{
    if (_container == nullptr || _container->empty())
    {
        throw std::out_of_range("Cannot decrement empty or uninitialized edgeIterator");
    }

    if (_mapIt != _container->end())
    {
        if (_setIt != _mapIt->second.begin())
        {
            --_setIt;
            if (!(*_setIt < _mapIt->first))
            {
                return *this;
            }
        }
    }

    while (_mapIt != _container->begin())
    {
        --_mapIt;
        if (!_mapIt->second.empty())
        {
            _setIt = std::prev(_mapIt->second.end());
            if (!(*_setIt < _mapIt->first))
            {
                return *this;
            }
        }
    }

    throw std::out_of_range("Cannot decrement begin edgeIterator");
}

template <typename T, bool isConst>
edgeIterator<T, isConst> edgeIterator<T, isConst>::operator--(int)
{
    edgeIterator<T, isConst> temp = *this;
    --(*this);
    return temp;
}

template <typename T, bool isConst>
template <bool otherConst>
bool edgeIterator<T, isConst>::operator==(const edgeIterator<T, otherConst> &other) const
{
    if (_container != other._container)
    {
        return false;
    }
    else if (_container == nullptr)
    {
        return true;
    }
    else if (_mapIt == _container->end() && other._mapIt == other._container->end())
    {
        return true;
    }

    return _mapIt == other._mapIt && _setIt == other._setIt;
}

template <typename T, bool isConst>
template <bool otherConst>
bool edgeIterator<T, isConst>::operator!=(const edgeIterator<T, otherConst> &other) const
{
    return !(*this == other);
}