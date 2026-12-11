#ifndef EDGEITERATOR_HPP

#define EDGEITERATOR_HPP
#include <cstddef>
#include <iterator>
#include <map>
#include <set>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T>
class graph;

template <typename T, bool isConst = false>
class edgeIterator
{
private:
    using container_type = std::map<T, std::set<T>>;
    using base_map_iterator = std::conditional_t<isConst, typename container_type::const_iterator, typename container_type::iterator>;
    using base_set_iterator = typename std::set<T>::const_iterator;
    using container_ptr = std::conditional_t<isConst, const container_type *, container_type *>;

    template <typename, bool>
    friend class edgeIterator;

    template <typename>
    friend class graph;

    struct arrow_proxy
    {
        std::pair<T, T> value;
        const std::pair<T, T> *operator->() const { return &value; }
    };

    container_ptr _container;
    base_map_iterator _mapIt;
    base_set_iterator _setIt;

    edgeIterator(container_ptr, base_map_iterator, base_set_iterator, bool = true);
    void advanceToValid();

public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = std::pair<T, T>;
    using difference_type = std::ptrdiff_t;
    using pointer = arrow_proxy;
    using reference = std::pair<T, T>;

    edgeIterator();

    template <bool otherConst, typename = std::enable_if_t<isConst && !otherConst>>
    edgeIterator(const edgeIterator<T, otherConst> &);

    reference operator*() const;
    pointer operator->() const;

    edgeIterator &operator++();
    edgeIterator operator++(int);
    edgeIterator &operator--();
    edgeIterator operator--(int);

    template <bool otherConst>
    bool operator==(const edgeIterator<T, otherConst> &other) const;

    template <bool otherConst>
    bool operator!=(const edgeIterator<T, otherConst> &other) const;
};

#include "../../src/graph/edgeIterator.cpp"

#endif