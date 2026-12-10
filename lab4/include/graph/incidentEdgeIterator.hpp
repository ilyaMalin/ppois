#ifndef INCIDENTEDGEITERATOR_HPP

#define INCIDENTEDGEITERATOR_HPP
#include <cstddef>
#include <iterator>
#include <set>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T>
class graph;

template <typename T, bool isConst = false>
class incidentEdgeIterator
{
private:
    using set_type = std::set<T>;
    using base_set_iterator = typename set_type::const_iterator;

    template <typename, bool>
    friend class incidentEdgeIterator;

    template <typename>
    friend class graph;

    struct arrow_proxy
    {
        std::pair<T, T> value;
        const std::pair<T, T> *operator->() const { return &value; }
    };

    T _origin;
    const set_type *_neighbors;
    base_set_iterator _setIt;

    incidentEdgeIterator(const T &, const set_type *, base_set_iterator);

public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = std::pair<T, T>;
    using difference_type = std::ptrdiff_t;
    using pointer = arrow_proxy;
    using reference = std::pair<T, T>;

    incidentEdgeIterator();

    template <bool otherConst, typename = std::enable_if_t<isConst && !otherConst>>
    incidentEdgeIterator(const incidentEdgeIterator<T, otherConst> &);

    reference operator*() const;
    pointer operator->() const;

    incidentEdgeIterator &operator++();
    incidentEdgeIterator operator++(int);
    incidentEdgeIterator &operator--();
    incidentEdgeIterator operator--(int);

    template <bool otherConst>
    bool operator==(const incidentEdgeIterator<T, otherConst> &) const;

    template <bool otherConst>
    bool operator!=(const incidentEdgeIterator<T, otherConst> &) const;
};

#include "../../src/graph/incidentEdgeIterator.cpp"

#endif