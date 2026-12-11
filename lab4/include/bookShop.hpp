#ifndef BOOKSHOP_HPP

#define BOOKSHOP_HPP
#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <iostream>

class bookShop
{
public:
    struct book
    {
        std::string _name;
        float _cost;
    };

    using iterator = std::vector<book>::iterator;

    bookShop(unsigned = 0);

    void setBook(const std::string &, const float &);
    float getCost(const std::string &) const;
    std::string getName(const float &) const;
    unsigned getMaxAmount() const;

    bool operator==(const bookShop &) const;
    bool operator<(const bookShop &) const;

    friend std::ostream &operator<<(std::ostream &, const bookShop &);

    iterator begin();
    iterator end();

private:
    std::vector<book> _book;
    unsigned _maxAmount;
};

#endif