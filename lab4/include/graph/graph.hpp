#ifndef GRAPH_HPP

#define GRAPH_HPP
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>

#include "vertexIterator.hpp"

template <typename T>
class graph
{
public:
    using vertex = T;
    using edge = std::pair<vertex, vertex>;
    using neighbors = std::set<vertex>;

    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference = const vertex &;
    using const_reference = const vertex &;
    using pointer = const vertex *;
    using const_pointer = const vertex *;

    using vertex_iterator = vertexIterator<T, false>;
    using const_vertex_iterator = vertexIterator<T, true>;
    using reverse_vertex_iterator = std::reverse_iterator<vertex_iterator>;
    using const_reverse_vertex_iterator = std::reverse_iterator<const_vertex_iterator>;

    using iterator = vertex_iterator;
    using const_iterator = const_vertex_iterator;
    using reverse_iterator = reverse_vertex_iterator;
    using const_reverse_iterator = const_reverse_vertex_iterator;

    graph() = default;
    graph(const graph &);
    ~graph() = default;

    bool empty() const;
    void clear();

    graph &operator=(const graph &);
    bool operator==(const graph &) const;
    bool operator!=(const graph &) const;
    bool operator<(const graph &) const;
    bool operator>(const graph &) const;
    bool operator<=(const graph &) const;
    bool operator>=(const graph &) const;

    template <typename U>
    friend std::ostream &operator<<(std::ostream &, const graph<U> &);

    void addVertex(const vertex &);
    void addEdge(const edge &);
    void removeVertex(const vertex &);
    void removeVertex(const_vertex_iterator);
    void removeEdge(const edge &);

    bool containsVertex(const vertex &) const;
    bool containsEdge(const edge &) const;

    size_t getAmountVertex() const;
    size_t getAmountEdge() const;
    size_t getVertexDegree(const vertex &) const;
    size_type getEdgeDegree(const edge &) const;

    vertex_iterator begin();
    vertex_iterator end();
    const_vertex_iterator begin() const;
    const_vertex_iterator end() const;
    const_vertex_iterator cbegin() const;
    const_vertex_iterator cend() const;
    reverse_vertex_iterator rbegin();
    reverse_vertex_iterator rend();
    const_reverse_vertex_iterator rbegin() const;
    const_reverse_vertex_iterator rend() const;
    const_reverse_vertex_iterator crbegin() const;
    const_reverse_vertex_iterator crend() const;

private:
    std::map<vertex, neighbors> _graph;
};

#endif