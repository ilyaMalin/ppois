#ifndef ADJACENTVERTEXITERATOR_HPP

#define ADJACENTVERTEXITERATOR_HPP
#include <cstddef>
#include <iterator>
#include <set>
#include <stdexcept>
#include <type_traits>

template <typename T>
class graph;

template <typename T, bool isConst = false>
class adjacentVertexIterator
{
private:
    using set_type = std::set<T>;
    using base_set_iterator = typename set_type::const_iterator;

    template <typename, bool>
    friend class adjacentVertexIterator;

    template <typename>
    friend class graph;

    const set_type *_neighbors;
    base_set_iterator _setIt;

    adjacentVertexIterator(const set_type *, base_set_iterator);

public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T *;
    using reference = const T &;

    adjacentVertexIterator();

    template <bool otherConst, typename = std::enable_if_t<isConst && !otherConst>>
    adjacentVertexIterator(const adjacentVertexIterator<T, otherConst> &);

    reference operator*() const;
    pointer operator->() const;

    adjacentVertexIterator &operator++();
    adjacentVertexIterator operator++(int);
    adjacentVertexIterator &operator--();
    adjacentVertexIterator operator--(int);

    template <bool otherConst>
    bool operator==(const adjacentVertexIterator<T, otherConst> &) const;

    template <bool otherConst>
    bool operator!=(const adjacentVertexIterator<T, otherConst> &) const;
};

#include "../../src/graph/adjacentVertexIterator.cpp"

#endif