#ifndef VERTEXITERATOR_HPP
#define VERTEXITERATOR_HPP

#include <cstddef>
#include <iterator>
#include <map>
#include <set>
#include <stdexcept>
#include <type_traits>

template <typename T>
class graph;

template <typename T, bool isConst = false>
class vertexIterator
{
private:
    using container_type = std::map<T, std::set<T>>;
    using base_iterator = std::conditional_t<isConst, typename container_type::const_iterator, typename container_type::iterator>;
    using container_ptr = std::conditional_t<isConst, const container_type *, container_type *>;

    template <typename, bool>
    friend class vertexIterator;

    template <typename>
    friend class graph;

    container_ptr _container;
    base_iterator _iterator;

    vertexIterator(container_ptr, base_iterator);
    base_iterator getBaseIterator() const;

public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T *;
    using reference = const T &;

    vertexIterator();

    template <bool otherConst, typename = std::enable_if_t<isConst && !otherConst>>
    vertexIterator(const vertexIterator<T, otherConst> &);

    reference operator*() const;
    pointer operator->() const;

    vertexIterator &operator++();
    vertexIterator operator++(int);
    vertexIterator &operator--();
    vertexIterator operator--(int);

    template <bool otherConst>
    bool operator==(const vertexIterator<T, otherConst> &) const;

    template <bool otherConst>
    bool operator!=(const vertexIterator<T, otherConst> &) const;
};

#include "../../src/graph/vertexIterator.cpp"

#endif