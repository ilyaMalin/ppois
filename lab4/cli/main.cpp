#include <limits>
#include <random>
#include <windows.h>

#include "../include/graph/graph.hpp"
#include "../include/sort/bucketSort.hpp"
#include "../include/sort/selectionSort.hpp"
#include "../include/bookShop.hpp"

namespace
{
    void clearInputStream()
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    int readIntValue(const std::string &promptText)
    {
        int inputValue{};
        while (true)
        {
            std::cout << promptText;
            if (std::cin >> inputValue)
            {
                return inputValue;
            }
            std::cout << "Ошибка ввода. Введите целое число.\n";
            clearInputStream();
        }
    }

    std::vector<int> createRandomIntVector(std::size_t elementCount, int minBound, int maxBound)
    {
        static std::mt19937 randomEngine{std::random_device{}()};
        std::uniform_int_distribution<int> valueDistribution(minBound, maxBound);
        std::vector<int> generatedValues(elementCount);
        for (auto &item : generatedValues)
        {
            item = valueDistribution(randomEngine);
        }
        return generatedValues;
    }

    void printIntVector(const std::vector<int> &values, const std::string &titleText = "")
    {
        if (!titleText.empty())
        {
            std::cout << titleText << ": ";
        }
        std::cout << "[";
        for (std::size_t idx = 0; idx < values.size(); ++idx)
        {
            std::cout << values[idx];
            if (idx + 1 < values.size())
            {
                std::cout << ", ";
            }
        }
        std::cout << "]\n";
    }

    void printShopVector(const std::vector<bookShop> &shops, const std::string &titleText = "")
    {
        if (!titleText.empty())
        {
            std::cout << titleText << ": ";
        }
        std::cout << "[\n";
        for (std::size_t idx = 0; idx < shops.size(); ++idx)
        {
            std::cout << "  [" << idx << "] (вместимость=" << shops[idx].getMaxAmount() << ") " << shops[idx]
                      << (idx + 1 < shops.size() ? "," : "") << "\n";
        }
        std::cout << "]\n";
    }

    void printGraphEdge(const std::pair<int, int> &edgePair)
    {
        std::cout << "(" << edgePair.first << " -- " << edgePair.second << ")";
    }

    std::vector<bookShop> createPresetBookShops()
    {
        bookShop shopOne(5);
        shopOne.setBook("Dune", 18.5f);
        shopOne.setBook("Hyperion", 21.0f);

        bookShop shopTwo(2);
        shopTwo.setBook("CppPrimer", 45.0f);

        bookShop shopThree(8);
        shopThree.setBook("CleanCode", 32.5f);
        shopThree.setBook("Sicp", 50.0f);
        shopThree.setBook("Refactoring", 39.0f);

        bookShop shopFour(3);
        shopFour.setBook("NineteenEightyFour", 12.0f);

        bookShop shopFive(6);
        shopFive.setBook("Algorithms", 60.0f);
        shopFive.setBook("Compilers", 55.0f);

        return {shopOne, shopTwo, shopThree, shopFour, shopFive};
    }

    void runSortingMenu(std::vector<int> &intItems, std::vector<bookShop> &shopItems)
    {
        bool useShopMode = false;

        while (true)
        {
            std::cout << "\n=== СОРТИРОВКА ===\n"
                      << "Текущий тип данных: " << (useShopMode ? "bookShop" : "int") << "\n";
            if (!useShopMode)
            {
                printIntVector(intItems, "Данные");
            }
            else
            {
                printShopVector(shopItems, "Данные");
            }

            std::cout << " 1 - переключить тип данных (int / bookShop)\n"
                      << " 2 - сгенерировать случайный int / загрузить готовые bookShop\n"
                      << " 3 - ввести массив int вручную\n"
                      << " 4 - selectionSort\n"
                      << " 5 - bucketSort\n"
                      << " 0 - назад в главное меню\n";

            int selectedOption = readIntValue("Выберите пункт: ");
            if (selectedOption == 0)
            {
                return;
            }

            try
            {
                switch (selectedOption)
                {
                case 1:
                {
                    useShopMode = !useShopMode;
                    std::cout << "Выбран тип данных: " << (useShopMode ? "bookShop" : "int") << "\n";
                    break;
                }
                case 2:
                {
                    if (!useShopMode)
                    {
                        int itemCount = readIntValue("Размер массива: ");
                        int minValue = readIntValue("Минимум: ");
                        int maxValue = readIntValue("Максимум: ");
                        if (itemCount < 0 || minValue > maxValue)
                        {
                            std::cout << "Некорректные параметры генерации.\n";
                            break;
                        }
                        intItems = createRandomIntVector(static_cast<std::size_t>(itemCount), minValue, maxValue);
                        printIntVector(intItems, "Новый массив");
                    }
                    else
                    {
                        shopItems = createPresetBookShops();
                        std::cout << "Загружены готовые экземпляры bookShop.\n";
                    }
                    break;
                }
                case 3:
                {
                    if (useShopMode)
                    {
                        std::cout << "Ручной ввод доступен только для int (переключите тип данных на int).\n";
                        break;
                    }
                    int itemCount = readIntValue("Количество элементов: ");
                    if (itemCount < 0)
                    {
                        std::cout << "Размер не может быть отрицательным.\n";
                        break;
                    }
                    intItems.clear();
                    intItems.reserve(static_cast<std::size_t>(itemCount));
                    for (int idx = 0; idx < itemCount; ++idx)
                    {
                        intItems.push_back(readIntValue("Элемент [" + std::to_string(idx) + "]: "));
                    }
                    break;
                }
                case 4:
                {
                    if (!useShopMode)
                    {
                        auto sortedCopy = intItems;
                        selectionSort(sortedCopy, std::less<int>{});
                        printIntVector(sortedCopy, "После selectionSort");
                    }
                    else
                    {
                        auto sortedCopy = shopItems;
                        selectionSort(sortedCopy, [](const bookShop &leftShop, const bookShop &rightShop)
                                      { return leftShop.getMaxAmount() < rightShop.getMaxAmount(); });
                        printShopVector(sortedCopy, "После selectionSort");
                    }
                    break;
                }
                case 5:
                {
                    int rawBucketCount = readIntValue("Количество корзин (>= 1): ");
                    if (rawBucketCount <= 0)
                    {
                        std::cout << "Количество корзин должно быть положительным.\n";
                        break;
                    }
                    std::size_t bucketCount = static_cast<std::size_t>(rawBucketCount);

                    if (!useShopMode)
                    {
                        auto sortedCopy = intItems;
                        if (sortedCopy.empty())
                        {
                            std::cout << "Массив пуст.\n";
                            break;
                        }
                        auto [minIter, maxIter] = std::minmax_element(sortedCopy.begin(), sortedCopy.end());
                        long long minVal = *minIter;
                        long long range = static_cast<long long>(*maxIter) - minVal + 1;

                        bucketSort(
                            sortedCopy,
                            bucketCount,
                            [minVal, range, bucketCount](int value)
                            {
                                long long offset = static_cast<long long>(value) - minVal;
                                return static_cast<std::size_t>((offset * static_cast<long long>(bucketCount)) / range);
                            },
                            std::less<int>{});

                        printIntVector(sortedCopy, "После bucketSort");
                    }
                    else
                    {
                        auto sortedCopy = shopItems;
                        if (sortedCopy.empty())
                        {
                            std::cout << "Список bookShop пуст.\n";
                            break;
                        }
                        auto [minIter, maxIter] = std::minmax_element(
                            sortedCopy.begin(), sortedCopy.end(),
                            [](const bookShop &leftShop, const bookShop &rightShop)
                            { return leftShop.getMaxAmount() < rightShop.getMaxAmount(); });
                        std::size_t minCap = minIter->getMaxAmount();
                        std::size_t range = maxIter->getMaxAmount() - minCap + 1;

                        bucketSort(
                            sortedCopy,
                            bucketCount,
                            [minCap, range, bucketCount](const bookShop &shopEntry)
                            {
                                std::size_t offset = shopEntry.getMaxAmount() - minCap;
                                return (offset * bucketCount) / range;
                            },
                            [](const bookShop &leftShop, const bookShop &rightShop)
                            {
                                return leftShop.getMaxAmount() < rightShop.getMaxAmount();
                            });

                        printShopVector(sortedCopy, "После bucketSort");
                    }
                    break;
                }
                default:
                    std::cout << "Неизвестный пункт меню.\n";
                    break;
                }
            }
            catch (const std::exception &error)
            {
                std::cout << "Ошибка: " << error.what() << "\n";
            }
        }
    }

    using IntGraph = graph<int>;

    void printGraphMenu()
    {
        std::cout << "\n=== ГРАФ ===\n"
                  << " 1  - добавить вершину\n"
                  << " 2  - добавить ребро\n"
                  << " 3  - удалить вершину (по значению)\n"
                  << " 4  - удалить ребро (по вершинам)\n"
                  << " 5  - проверить наличие вершины\n"
                  << " 6  - проверить наличие ребра\n"
                  << " 7  - количество вершин и рёбер\n"
                  << " 8  - степень вершины\n"
                  << " 9  - степень ребра\n"
                  << " 10 - обход вершин (прямой / обратный / константный)\n"
                  << " 11 - обход рёбер (прямой / обратный / константный)\n"
                  << " 12 - рёбра, инцидентные вершине\n"
                  << " 13 - вершины, смежные с вершиной\n"
                  << " 14 - удалить вершину по итератору (по индексу позиции)\n"
                  << " 15 - удалить ребро по итератору (по индексу позиции)\n"
                  << " 16 - создать копию\n"
                  << " 17 - сравнить с копией\n"
                  << " 18 - вывести граф\n"
                  << " 19 - очистить граф\n"
                  << " 0  - назад в главное меню\n";
    }

    void runGraphMenu()
    {
        IntGraph mainGraph;
        IntGraph copiedGraph;
        bool hasCopiedGraph = false;

        while (true)
        {
            printGraphMenu();
            int selectedOption = readIntValue("Выберите пункт: ");
            if (selectedOption == 0)
            {
                return;
            }

            try
            {
                switch (selectedOption)
                {
                case 1:
                {
                    int vertexValue = readIntValue("Значение вершины: ");
                    mainGraph.addVertex(vertexValue);
                    std::cout << "Вершина " << vertexValue << " добавлена.\n";
                    break;
                }
                case 2:
                {
                    int firstVertex = readIntValue("Первая вершина ребра: ");
                    int secondVertex = readIntValue("Вторая вершина ребра: ");
                    mainGraph.addEdge({firstVertex, secondVertex});
                    std::cout << "Ребро (" << firstVertex << " -- " << secondVertex << ") добавлено.\n";
                    break;
                }
                case 3:
                {
                    int vertexValue = readIntValue("Значение вершины для удаления: ");
                    mainGraph.removeVertex(vertexValue);
                    std::cout << "Вершина " << vertexValue << " удалена.\n";
                    break;
                }
                case 4:
                {
                    int firstVertex = readIntValue("Первая вершина ребра для удаления: ");
                    int secondVertex = readIntValue("Вторая вершина ребра для удаления: ");
                    mainGraph.removeEdge({firstVertex, secondVertex});
                    std::cout << "Ребро (" << firstVertex << " -- " << secondVertex << ") удалено.\n";
                    break;
                }
                case 5:
                {
                    int vertexValue = readIntValue("Проверяемая вершина: ");
                    std::cout << "Вершина " << vertexValue << " существует: "
                              << (mainGraph.containsVertex(vertexValue) ? "да" : "нет") << "\n";
                    break;
                }
                case 6:
                {
                    int firstVertex = readIntValue("Первая вершина ребра: ");
                    int secondVertex = readIntValue("Вторая вершина ребра: ");
                    std::cout << "Ребро (" << firstVertex << " -- " << secondVertex << ") существует: "
                              << (mainGraph.containsEdge({firstVertex, secondVertex}) ? "да" : "нет") << "\n";
                    break;
                }
                case 7:
                {
                    std::cout << "Вершин: " << mainGraph.getAmountVertex()
                              << ", рёбер: " << mainGraph.getAmountEdge()
                              << ", пуст: " << (mainGraph.empty() ? "да" : "нет") << "\n";
                    break;
                }
                case 8:
                {
                    int vertexValue = readIntValue("Вершина: ");
                    std::cout << "Степень вершины " << vertexValue << ": "
                              << mainGraph.getVertexDegree(vertexValue) << "\n";
                    break;
                }
                case 9:
                {
                    int firstVertex = readIntValue("Первая вершина ребра: ");
                    int secondVertex = readIntValue("Вторая вершина ребра: ");
                    std::cout << "Степень ребра (" << firstVertex << " -- " << secondVertex << "): "
                              << mainGraph.getEdgeDegree({firstVertex, secondVertex}) << "\n";
                    break;
                }
                case 10:
                {
                    std::cout << "Прямой обход вершин: ";
                    for (auto iter = mainGraph.begin(); iter != mainGraph.end(); ++iter)
                    {
                        std::cout << *iter << " ";
                    }
                    std::cout << "\nОбратный обход вершин: ";
                    for (auto iter = mainGraph.rbegin(); iter != mainGraph.rend(); ++iter)
                    {
                        std::cout << *iter << " ";
                    }
                    std::cout << "\nКонстантный обход вершин: ";
                    const IntGraph &constGraphRef = mainGraph;
                    for (auto iter = constGraphRef.cbegin(); iter != constGraphRef.cend(); ++iter)
                    {
                        std::cout << *iter << " ";
                    }
                    std::cout << "\n";
                    break;
                }
                case 11:
                {
                    std::cout << "Прямой обход рёбер: ";
                    for (auto iter = mainGraph.edgesBegin(); iter != mainGraph.edgesEnd(); ++iter)
                    {
                        printGraphEdge(*iter);
                        std::cout << " ";
                    }
                    std::cout << "\nОбратный обход рёбер: ";
                    for (auto iter = mainGraph.redgesBegin(); iter != mainGraph.redgesEnd(); ++iter)
                    {
                        printGraphEdge(*iter);
                        std::cout << " ";
                    }
                    std::cout << "\nКонстантный обход рёбер: ";
                    const IntGraph &constGraphRef = mainGraph;
                    for (auto iter = constGraphRef.cedgesBegin(); iter != constGraphRef.cedgesEnd(); ++iter)
                    {
                        printGraphEdge(*iter);
                        std::cout << " ";
                    }
                    std::cout << "\n";
                    break;
                }
                case 12:
                {
                    int vertexValue = readIntValue("Вершина: ");
                    std::cout << "Инцидентные рёбра вершины " << vertexValue << ": ";
                    for (auto iter = mainGraph.incidentEdgesBegin(vertexValue); iter != mainGraph.incidentEdgesEnd(vertexValue); ++iter)
                    {
                        printGraphEdge(*iter);
                        std::cout << " ";
                    }
                    std::cout << "\nОбратный обход инцидентных рёбер: ";
                    for (auto iter = mainGraph.rincidentEdgesBegin(vertexValue); iter != mainGraph.rincidentEdgesEnd(vertexValue); ++iter)
                    {
                        printGraphEdge(*iter);
                        std::cout << " ";
                    }
                    std::cout << "\n";
                    break;
                }
                case 13:
                {
                    int vertexValue = readIntValue("Вершина: ");
                    std::cout << "Смежные вершины для " << vertexValue << ": ";
                    for (auto iter = mainGraph.adjacentVerticesBegin(vertexValue); iter != mainGraph.adjacentVerticesEnd(vertexValue); ++iter)
                    {
                        std::cout << *iter << " ";
                    }
                    std::cout << "\nОбратный обход смежных вершин: ";
                    for (auto iter = mainGraph.radjacentVerticesBegin(vertexValue); iter != mainGraph.radjacentVerticesEnd(vertexValue); ++iter)
                    {
                        std::cout << *iter << " ";
                    }
                    std::cout << "\n";
                    break;
                }
                case 14:
                {
                    std::size_t vertexTotal = mainGraph.getAmountVertex();
                    int positionIndex = readIntValue("Индекс вершины (0.." +
                                                     std::to_string(vertexTotal > 0 ? vertexTotal - 1 : 0) + "): ");
                    if (positionIndex < 0 || static_cast<std::size_t>(positionIndex) >= vertexTotal)
                    {
                        std::cout << "Индекс вне диапазона.\n";
                        break;
                    }
                    auto vertexIter = mainGraph.cbegin();
                    std::advance(vertexIter, positionIndex);
                    mainGraph.removeVertex(vertexIter);
                    std::cout << "Вершина по индексу " << positionIndex << " удалена.\n";
                    break;
                }
                case 15:
                {
                    std::size_t edgeTotal = mainGraph.getAmountEdge();
                    int positionIndex = readIntValue("Индекс ребра (0.." +
                                                     std::to_string(edgeTotal > 0 ? edgeTotal - 1 : 0) + "): ");
                    if (positionIndex < 0 || static_cast<std::size_t>(positionIndex) >= edgeTotal)
                    {
                        std::cout << "Индекс вне диапазона.\n";
                        break;
                    }
                    auto edgeIter = mainGraph.cedgesBegin();
                    std::advance(edgeIter, positionIndex);
                    mainGraph.removeEdge(edgeIter);
                    std::cout << "Ребро по индексу " << positionIndex << " удалено.\n";
                    break;
                }
                case 16:
                {
                    IntGraph temporaryCopy(mainGraph);
                    copiedGraph = temporaryCopy;
                    hasCopiedGraph = true;
                    std::cout << "Копия создана: да\n";
                    break;
                }
                case 17:
                {
                    if (!hasCopiedGraph)
                    {
                        std::cout << "Копия ещё не создана (сначала выберите пункт 16).\n";
                        break;
                    }
                    std::cout << "graph == copy: " << (mainGraph == copiedGraph ? "да" : "нет") << "\n"
                              << "graph != copy: " << (mainGraph != copiedGraph ? "да" : "нет") << "\n"
                              << "graph <  copy: " << (mainGraph < copiedGraph ? "да" : "нет") << "\n"
                              << "graph <= copy: " << (mainGraph <= copiedGraph ? "да" : "нет") << "\n"
                              << "graph >  copy: " << (mainGraph > copiedGraph ? "да" : "нет") << "\n"
                              << "graph >= copy: " << (mainGraph >= copiedGraph ? "да" : "нет") << "\n";
                    break;
                }
                case 18:
                {
                    std::cout << mainGraph << "\n";
                    break;
                }
                case 19:
                {
                    mainGraph.clear();
                    std::cout << "Граф очищен.\n";
                    break;
                }
                default:
                    std::cout << "Неизвестный пункт меню.\n";
                    break;
                }
            }
            catch (const std::exception &error)
            {
                std::cout << "Ошибка: " << error.what() << "\n";
            }
        }
    }
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    std::vector<int> initialIntItems = {38, 27, 43, 3, 9, 82, 10};
    std::vector<bookShop> initialShopItems = createPresetBookShops();

    while (true)
    {
        std::cout << "\n==============================\n"
                  << "     ГЛАВНОЕ МЕНЮ ТЕСТОВ\n"
                  << "==============================\n"
                  << " 1 - Сортировка\n"
                  << " 2 - Граф\n"
                  << " 0 - Выход\n";

        int selectedMode = readIntValue("Выберите режим: ");
        if (selectedMode == 0)
        {
            std::cout << "Выход.\n";
            return 0;
        }
        if (selectedMode == 1)
        {
            runSortingMenu(initialIntItems, initialShopItems);
        }
        else if (selectedMode == 2)
        {
            runGraphMenu();
        }
        else
        {
            std::cout << "Неизвестный режим.\n";
        }
    }
}