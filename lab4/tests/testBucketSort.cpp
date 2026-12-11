#include <UnitTest++/UnitTest++.h>
#include "bucketSort.hpp"
#include <deque>
#include <list>
#include <stdexcept>

std::size_t intBucket(const int &a) { return a / 10; }
std::size_t floatBucket(const float &a) { return static_cast<std::size_t>(a); }

template <typename T, typename BucketFn, typename Cmp>
void checkVectorBucketSort(std::vector<T> input, const std::vector<T> &expected,
                           std::size_t buckets, BucketFn bucketFn, Cmp cmp,
                           const T &outOfRangeValue)
{
    bucketSort(input, buckets, bucketFn, cmp);
    CHECK_EQUAL(expected.size(), input.size());
    for (std::size_t i = 0; i < expected.size(); ++i)
    {
        CHECK_EQUAL(expected[i], input[i]);
    }

    CHECK_THROW(bucketSort(input, 0, bucketFn, cmp), std::invalid_argument);
    std::vector<T> bad = {outOfRangeValue};
    CHECK_THROW(bucketSort(bad, 1, bucketFn, cmp), std::out_of_range);
}

TEST(BUCKETSORTITERATORFULL)
{
    int arr[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int res[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    bucketSort(arr, arr + 10, 5, intBucket);
    CHECK_ARRAY_EQUAL(arr, res, 10);

    CHECK_THROW(bucketSort(arr, arr + 10, 0, intBucket), std::invalid_argument);
    CHECK_THROW(bucketSort(arr, arr + 10, 1, intBucket), std::out_of_range);

    int revRes[] = {9, 8, 7, 6, 5, 4, 3, 2, 1, 10};
    bucketSort(arr, arr + 10, 5, intBucket, std::greater<int>());
    CHECK_ARRAY_EQUAL(arr, revRes, 10);

    CHECK_THROW(bucketSort(arr, arr + 10, 0, intBucket, std::greater<int>()), std::invalid_argument);
    CHECK_THROW(bucketSort(arr, arr + 10, 1, intBucket, std::greater<int>()), std::out_of_range);
}

TEST(BUCKETSORTVECTORFULL)
{
    std::vector<float> vec = {4.5f, 1.2f, 3.8f, 0.1f, 2.9f};
    std::vector<float> res = {0.1f, 1.2f, 2.9f, 3.8f, 4.5f};

    bucketSort(vec, 5, floatBucket);
    CHECK_ARRAY_EQUAL(vec, res, 5);

    CHECK_THROW(bucketSort(vec, 0, floatBucket), std::invalid_argument);
    CHECK_THROW(bucketSort(vec, 2, floatBucket), std::out_of_range);

    std::vector<float> vec2 = {1.2f, 1.8f, 0.5f, 0.9f};
    std::vector<float> revRes = {0.9f, 0.5f, 1.8f, 1.2f};
    bucketSort(vec2, 5, floatBucket, std::greater<float>());
    CHECK_ARRAY_EQUAL(vec2, revRes, 4);

    CHECK_THROW(bucketSort(vec2, 0, floatBucket, std::greater<float>()), std::invalid_argument);
    CHECK_THROW(bucketSort(vec2, 1, floatBucket, std::greater<float>()), std::out_of_range);
}

TEST(BUCKETSORTEDGECASES)
{
    std::vector<int> emptyVec;
    bucketSort(emptyVec, 3, intBucket, std::less<int>());
    CHECK(emptyVec.empty());

    int single[] = {42};
    bucketSort(single, single, 1, intBucket, std::less<int>());
    CHECK_EQUAL(42, single[0]);

    std::vector<int> oneVec = {7};
    bucketSort(oneVec, 4, intBucket, std::less<int>());
    CHECK_EQUAL(7, oneVec[0]);

    std::vector<int> sameBucket = {5, 2, 5, 1, 9, 2};
    std::vector<int> sameRes = {1, 2, 2, 5, 5, 9};
    bucketSort(sameBucket, 3, intBucket, std::less<int>());
    CHECK_ARRAY_EQUAL(sameBucket, sameRes, 6);

    CHECK_THROW(bucketSort(emptyVec, 0, intBucket, std::less<int>()), std::invalid_argument);
    CHECK_THROW(bucketSort(oneVec, 0, intBucket, std::less<int>()), std::invalid_argument);
    std::vector<int> outOfBounds = {25};
    CHECK_THROW(bucketSort(outOfBounds, 2, intBucket, std::less<int>()), std::out_of_range);
}

TEST(BUCKETSORTSTABILITY)
{
    using Item = std::pair<int, int>;
    std::vector<Item> items = {
        {12, 0}, {5, 1}, {12, 2}, {21, 3}, {5, 4}, {12, 5}};

    auto byKeyBucket = [](const Item &item) -> std::size_t
    {
        return static_cast<std::size_t>(item.first / 10);
    };
    auto byKeyLess = [](const Item &a, const Item &b)
    {
        return a.first < b.first;
    };

    bucketSort(items, 3, byKeyBucket, byKeyLess);

    CHECK_EQUAL(5, items[0].first);
    CHECK_EQUAL(1, items[0].second);
    CHECK_EQUAL(5, items[1].first);
    CHECK_EQUAL(4, items[1].second);
    CHECK_EQUAL(12, items[2].first);
    CHECK_EQUAL(0, items[2].second);
    CHECK_EQUAL(12, items[3].first);
    CHECK_EQUAL(2, items[3].second);
    CHECK_EQUAL(12, items[4].first);
    CHECK_EQUAL(5, items[4].second);
    CHECK_EQUAL(21, items[5].first);
    CHECK_EQUAL(3, items[5].second);

    CHECK_THROW(bucketSort(items, 0, byKeyBucket, byKeyLess), std::invalid_argument);
    CHECK_THROW(bucketSort(items, 2, byKeyBucket, byKeyLess), std::out_of_range);
}

TEST(BUCKETSORTNUMERICTYPES)
{
    checkVectorBucketSort<int>(
        {25, 3, 18, 1, 12}, {3, 1, 18, 12, 25}, 3,
        intBucket, std::greater<int>{}, 25);

    checkVectorBucketSort<double>(
        {2.5, 0.3, 1.8, 0.1, 1.2}, {0.1, 0.3, 1.2, 1.8, 2.5}, 3,
        [](double x)
        { return static_cast<std::size_t>(x); },
        std::less<double>{}, 5.0);

    checkVectorBucketSort<double>(
        {0.5, 0.3, 1.8, 1.2}, {0.5, 0.3, 1.8, 1.2}, 3,
        [](double x)
        { return static_cast<std::size_t>(x); },
        std::greater<double>{}, 5.0);

    checkVectorBucketSort<long>(
        {25L, 3L, 14L, 7L}, {3L, 7L, 14L, 25L}, 3,
        [](long x)
        { return static_cast<std::size_t>(x / 10); },
        std::less<long>{}, 30L);

    checkVectorBucketSort<long>(
        {15L, 13L, 4L, 7L}, {7L, 4L, 15L, 13L}, 3,
        [](long x)
        { return static_cast<std::size_t>(x / 10); },
        std::greater<long>{}, 30L);

    checkVectorBucketSort<long long>(
        {22LL, 5LL, 11LL}, {5LL, 11LL, 22LL}, 3,
        [](long long x)
        { return static_cast<std::size_t>(x / 10); },
        std::less<long long>{}, 40LL);

    checkVectorBucketSort<unsigned int>(
        {21u, 4u, 15u, 2u}, {2u, 4u, 15u, 21u}, 3,
        [](unsigned int x)
        { return static_cast<std::size_t>(x / 10); },
        std::less<unsigned int>{}, 25u);

    checkVectorBucketSort<unsigned long>(
        {29ul, 1ul, 17ul}, {1ul, 17ul, 29ul}, 3,
        [](unsigned long x)
        { return static_cast<std::size_t>(x / 10); },
        std::less<unsigned long>{}, 25ul);

    checkVectorBucketSort<short>(
        {short(24), short(6), short(13)}, {short(6), short(13), short(24)}, 3,
        [](short x)
        { return static_cast<std::size_t>(x / 10); },
        std::less<short>{}, short(20));

    checkVectorBucketSort<short>(
        {short(4), short(6), short(13), short(19)}, {short(6), short(4), short(19), short(13)}, 3,
        [](short x)
        { return static_cast<std::size_t>(x / 10); },
        std::greater<short>{}, short(20));

    checkVectorBucketSort<char>(
        {'c', 'a', 'b', 'd'}, {'a', 'b', 'c', 'd'}, 4,
        [](char c)
        { return static_cast<std::size_t>(c - 'a'); },
        std::less<char>{}, 'z');
}

TEST(BUCKETSORTSTRINGSANDCONTAINERS)
{
    checkVectorBucketSort<std::string>(
        {"cat", "apple", "bat", "ant"}, {"ant", "apple", "bat", "cat"}, 3,
        [](const std::string &s)
        { return static_cast<std::size_t>(s[0] - 'a'); },
        std::less<std::string>{}, "zoo");

    checkVectorBucketSort<std::string>(
        {"pear", "fig", "kiwi", "a"}, {"a", "fig", "pear", "kiwi"}, 5,
        [](const std::string &s)
        { return s.size(); },
        [](const std::string &a, const std::string &b)
        { return a.size() < b.size(); },
        "longword");

    std::deque<int> dq = {23, 4, 15, 1, 12};
    bucketSort(dq.begin(), dq.end(), 3, intBucket, std::less<int>{});
    std::vector<int> dqExpected = {1, 4, 12, 15, 23};
    std::vector<int> dqActual(dq.begin(), dq.end());
    CHECK_ARRAY_EQUAL(dqExpected, dqActual, 5);
    CHECK_THROW(bucketSort(dq.begin(), dq.end(), 0, intBucket, std::less<int>{}), std::invalid_argument);
    CHECK_THROW(bucketSort(dq.begin(), dq.end(), 1, intBucket, std::less<int>{}), std::out_of_range);

    std::list<int> lst = {21, 9, 14, 2};
    bucketSort(lst.begin(), lst.end(), 3, intBucket, std::less<int>{});
    std::vector<int> lstExpected = {2, 9, 14, 21};
    std::vector<int> lstActual(lst.begin(), lst.end());
    CHECK_ARRAY_EQUAL(lstExpected, lstActual, 4);
    CHECK_THROW(bucketSort(lst.begin(), lst.end(), 0, intBucket, std::less<int>{}), std::invalid_argument);
    CHECK_THROW(bucketSort(lst.begin(), lst.end(), 1, intBucket, std::less<int>{}), std::out_of_range);
}