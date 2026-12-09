#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "aircraft.hpp"
#include "flight.hpp"
#include "passenger.hpp"
#include "crewMember.hpp"
#include "gate.hpp"
#include "fuelDepot.hpp"
#include "maintenanceHangar.hpp"
#include "deicingService.hpp"
#include "data.hpp"

using std::cin;
using std::cout;
using std::string;

static int askInt(const string &p)
{
    cout << p;
    int v = 0;
    cin >> v;
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return v;
}
static double askDouble(const string &p)
{
    cout << p;
    double v = 0;
    cin >> v;
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return v;
}
static string askText(const string &p)
{
    cout << p;
    string v;
    std::getline(cin, v);
    return v;
}

struct AircraftSlot
{
    aircraft plane;
    string tailNumber;
    bool inMaintenance = false;
    int assignedFlightIndex = -1;
};

struct CrewSlot
{
    crewMember member;
    string employeeId;
    string role;
    int assignedFlightIndex = -1;
};

struct PassengerSlot
{
    passenger person;
    string passportNumber;
    string fullName;
    int flightIndex = -1;
    bool checkedIn = false;
    bool boarded = false;
};

struct FlightSlot
{
    flight flightObject;
    string flightNumber;
    int aircraftIndex = -1;
    std::vector<int> crewIndices;
    string gateId;
    bool boardingOpen = false;
    bool departed = false;
};

struct SystemState
{
    std::vector<AircraftSlot> aircraftPool;
    std::vector<CrewSlot> crewPool;
    std::vector<PassengerSlot> passengerPool;
    std::vector<FlightSlot> flightPool;
    maintenanceHangar maintenance{"HANGAR", 4};
    fuelDepot fuel{50000.0, 1.2};
};
static SystemState state;

static bool aircraftAvailable(int index)
{
    if (index < 0 || index >= (int)state.aircraftPool.size())
        return false;
    const auto &a = state.aircraftPool[index];
    return !a.inMaintenance && a.assignedFlightIndex == -1;
}

static int countCrewByRole(int flightIndex, const string &wantedRole)
{
    int count = 0;
    for (int ci : state.flightPool[flightIndex].crewIndices)
        if (state.crewPool[ci].role == wantedRole)
            ++count;
    return count;
}

static bool readyForBoarding(int flightIndex)
{
    const auto &f = state.flightPool[flightIndex];
    return f.aircraftIndex >= 0 && countCrewByRole(flightIndex, "Пилот") >= 1 && countCrewByRole(flightIndex, "Стюард") >= 1 && !f.gateId.empty() && !f.departed;
}

static void printAircraft(int i)
{
    const auto &a = state.aircraftPool[i];
    string st = a.inMaintenance ? "[ТО]" : (a.assignedFlightIndex >= 0 ? "[рейс]" : "[свободен]");
    cout << "[" << i << "] " << a.tailNumber << " " << st << "\n";
}
static void printCrew(int i)
{
    const auto &c = state.crewPool[i];
    string st = c.assignedFlightIndex >= 0 ? "[рейс]" : "[свободен]";
    cout << "[" << i << "] " << c.employeeId << " " << c.role << " " << st << "\n";
}
static void printPassenger(int i)
{
    const auto &p = state.passengerPool[i];
    string fl = p.flightIndex >= 0 ? state.flightPool[p.flightIndex].flightNumber : "-";
    string st = p.boarded ? "[на борту]" : (p.checkedIn ? "[check-in]" : "[ожидает]");
    cout << "[" << i << "] " << p.passportNumber << " " << p.fullName << " рейс:" << fl << " " << st << "\n";
}
static void printFlight(int i)
{
    const auto &f = state.flightPool[i];
    string ac = f.aircraftIndex >= 0 ? state.aircraftPool[f.aircraftIndex].tailNumber : "-";
    string gt = f.gateId.empty() ? "-" : f.gateId;
    string st = f.departed ? "Отправлен" : f.boardingOpen    ? "Посадка"
                                       : readyForBoarding(i) ? "Готов"
                                                             : "Подготовка";
    cout << "[" << i << "] " << f.flightNumber << " ВС:" << ac
         << " Экипаж:" << f.crewIndices.size() << " Гейт:" << gt << " " << st << "\n";
}

static void registerAircraft()
{
    string tailNumber = askText("Хвостовой номер: ");
    string model = askText("Модель: ");
    int maxSeats = askInt("Мест: ");
    int maxTons = askInt("Грузоподъёмность (т): ");
    try
    {
        AircraftSlot slot{aircraft(tailNumber, model, maxSeats, maxTons), tailNumber};
        state.aircraftPool.push_back(slot);
        cout << "ВС " << tailNumber << " зарегистрирован.\n";
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void sendToMaintenance()
{
    if (state.aircraftPool.empty())
    {
        cout << "Парк пуст.\n";
        return;
    }
    for (int i = 0; i < (int)state.aircraftPool.size(); ++i)
        printAircraft(i);
    int i = askInt("Индекс ВС: ");
    if (i < 0 || i >= (int)state.aircraftPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    auto &a = state.aircraftPool[i];
    if (a.inMaintenance)
    {
        cout << "Уже в ТО.\n";
        return;
    }
    if (a.assignedFlightIndex >= 0)
    {
        cout << "Назначен на рейс " << state.flightPool[a.assignedFlightIndex].flightNumber << " — нельзя в ТО.\n";
        return;
    }
    try
    {
        state.maintenance.admitAircraft(a.plane);
        a.inMaintenance = true;
        cout << "ВС " << a.tailNumber << " в ТО.\n";
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void returnFromMaintenance()
{
    if (state.aircraftPool.empty())
    {
        cout << "Парк пуст.\n";
        return;
    }
    for (int i = 0; i < (int)state.aircraftPool.size(); ++i)
        if (state.aircraftPool[i].inMaintenance)
            printAircraft(i);
    int i = askInt("Индекс ВС: ");
    if (i < 0 || i >= (int)state.aircraftPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    auto &a = state.aircraftPool[i];
    if (!a.inMaintenance)
    {
        cout << "Не в ТО.\n";
        return;
    }
    a.plane.clearMaintenance();
    a.inMaintenance = false;
    state.maintenance.releaseBay();
    cout << "ВС " << a.tailNumber << " вернулся из ТО.\n";
}

static void runAircraftMenu()
{
    while (true)
    {
        cout << "\n--- Парк ВС (" << state.aircraftPool.size() << ") ---\n"
             << "1. Регистрация\n2. Показать\n3. В ТО\n4. Из ТО\n0. Назад\n";
        int choice = askInt("Выбор: ");
        if (choice == 0)
            return;
        switch (choice)
        {
        case 1:
            registerAircraft();
            break;
        case 2:
            for (int i = 0; i < (int)state.aircraftPool.size(); ++i)
                printAircraft(i);
            break;
        case 3:
            sendToMaintenance();
            break;
        case 4:
            returnFromMaintenance();
            break;
        default:
            cout << "Неизвестный пункт.\n";
        }
    }
}

static void registerCrewMember()
{
    string employeeId = askText("Табельный номер: ");
    cout << "Роль [1-Пилот, 2-Стюард]: ";
    int roleChoice = askInt("");
    string role = (roleChoice == 1) ? "Пилот" : "Стюард";
    try
    {
        CrewSlot slot{crewMember(employeeId, role, 0), employeeId, role};
        state.crewPool.push_back(slot);
        cout << role << " " << employeeId << " зарегистрирован.\n";
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void runCrewMenu()
{
    while (true)
    {
        cout << "\n--- Экипаж (" << state.crewPool.size() << ") ---\n"
             << "1. Регистрация\n2. Показать\n0. Назад\n";
        int choice = askInt("Выбор: ");
        if (choice == 0)
            return;
        switch (choice)
        {
        case 1:
            registerCrewMember();
            break;
        case 2:
            for (int i = 0; i < (int)state.crewPool.size(); ++i)
                printCrew(i);
            break;
        default:
            cout << "Неизвестный пункт.\n";
        }
    }
}

static void createFlight()
{
    string number = askText("Номер рейса: ");
    string origin = askText("Откуда: ");
    string dest = askText("Куда: ");
    try
    {
        FlightSlot slot{flight(number, origin, dest), number};
        state.flightPool.push_back(slot);
        cout << "Рейс " << number << " создан. Назначьте ВС, экипаж, гейт.\n";
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void assignAircraft()
{
    if (state.flightPool.empty() || state.aircraftPool.empty())
    {
        cout << "Нужны рейсы и ВС.\n";
        return;
    }
    for (int i = 0; i < (int)state.flightPool.size(); ++i)
        printFlight(i);
    int fi = askInt("Индекс рейса: ");
    if (fi < 0 || fi >= (int)state.flightPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    if (state.flightPool[fi].departed)
    {
        cout << "Рейс отправлен.\n";
        return;
    }
    for (int i = 0; i < (int)state.aircraftPool.size(); ++i)
        printAircraft(i);
    int ai = askInt("Индекс ВС: ");
    if (!aircraftAvailable(ai))
    {
        cout << "ВС недоступен.\n";
        return;
    }
    auto &f = state.flightPool[fi];
    if (f.aircraftIndex >= 0)
        state.aircraftPool[f.aircraftIndex].assignedFlightIndex = -1;
    f.aircraftIndex = ai;
    state.aircraftPool[ai].assignedFlightIndex = fi;
    cout << "ВС " << state.aircraftPool[ai].tailNumber << " на рейс " << f.flightNumber << "\n";
}

static void assignCrew()
{
    if (state.flightPool.empty() || state.crewPool.empty())
    {
        cout << "Нужны рейсы и экипаж.\n";
        return;
    }
    for (int i = 0; i < (int)state.flightPool.size(); ++i)
        printFlight(i);
    int fi = askInt("Индекс рейса: ");
    if (fi < 0 || fi >= (int)state.flightPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    if (state.flightPool[fi].departed)
    {
        cout << "Рейс отправлен.\n";
        return;
    }
    for (int i = 0; i < (int)state.crewPool.size(); ++i)
        printCrew(i);
    int ci = askInt("Индекс члена экипажа: ");
    if (ci < 0 || ci >= (int)state.crewPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    if (state.crewPool[ci].assignedFlightIndex >= 0)
    {
        cout << "Уже назначен.\n";
        return;
    }
    state.flightPool[fi].crewIndices.push_back(ci);
    state.crewPool[ci].assignedFlightIndex = fi;
    cout << state.crewPool[ci].role << " " << state.crewPool[ci].employeeId
         << " на рейс " << state.flightPool[fi].flightNumber << "\n";
}

static void assignGate()
{
    if (state.flightPool.empty())
    {
        cout << "Рейсов нет.\n";
        return;
    }
    for (int i = 0; i < (int)state.flightPool.size(); ++i)
        printFlight(i);
    int fi = askInt("Индекс рейса: ");
    if (fi < 0 || fi >= (int)state.flightPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    auto &f = state.flightPool[fi];
    if (f.departed)
    {
        cout << "Рейс отправлен.\n";
        return;
    }
    string gateId = askText("Код гейта: ");
    try
    {
        gate target(gateId);
        target.assignFlight(f.flightNumber);
        f.gateId = gateId;
        cout << "Гейт " << gateId << " на рейс " << f.flightNumber << "\n";
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void openBoarding()
{
    if (state.flightPool.empty())
    {
        cout << "Рейсов нет.\n";
        return;
    }
    for (int i = 0; i < (int)state.flightPool.size(); ++i)
        printFlight(i);
    int fi = askInt("Индекс рейса: ");
    if (fi < 0 || fi >= (int)state.flightPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    auto &f = state.flightPool[fi];
    if (f.departed)
    {
        cout << "Уже отправлен.\n";
        return;
    }
    if (f.boardingOpen)
    {
        cout << "Уже открыта.\n";
        return;
    }
    if (!readyForBoarding(fi))
    {
        cout << "Нельзя открыть посадку. Не хватает:\n";
        if (f.aircraftIndex < 0)
            cout << "  - ВС\n";
        if (countCrewByRole(fi, "Пилот") < 1)
            cout << "  - пилот\n";
        if (countCrewByRole(fi, "Стюард") < 1)
            cout << "  - стюард\n";
        if (f.gateId.empty())
            cout << "  - гейт\n";
        return;
    }
    f.flightObject.openBoarding();
    f.boardingOpen = true;
    cout << "Посадка на " << f.flightNumber << " открыта.\n";
}

static void depart()
{
    if (state.flightPool.empty())
    {
        cout << "Рейсов нет.\n";
        return;
    }
    for (int i = 0; i < (int)state.flightPool.size(); ++i)
        if (!state.flightPool[i].departed)
            printFlight(i);
    int fi = askInt("Индекс рейса: ");
    if (fi < 0 || fi >= (int)state.flightPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    auto &f = state.flightPool[fi];
    if (f.departed)
    {
        cout << "Уже отправлен.\n";
        return;
    }
    if (!f.boardingOpen)
    {
        cout << "Сначала откройте посадку.\n";
        return;
    }
    if (f.flightObject.markDeparted())
    {
        f.departed = true;
        f.boardingOpen = false;
        cout << "Рейс " << f.flightNumber << " отправлен.\n";
    }
}

static void completeFlight()
{
    if (state.flightPool.empty())
    {
        cout << "Рейсов нет.\n";
        return;
    }
    bool anyDeparted = false;
    for (int i = 0; i < (int)state.flightPool.size(); ++i)
        if (state.flightPool[i].departed)
        {
            printFlight(i);
            anyDeparted = true;
        }
    if (!anyDeparted)
    {
        cout << "Нет отправленных.\n";
        return;
    }
    int fi = askInt("Индекс рейса: ");
    if (fi < 0 || fi >= (int)state.flightPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    auto &f = state.flightPool[fi];
    if (!f.departed)
    {
        cout << "Не отправлен.\n";
        return;
    }
    if (f.aircraftIndex >= 0)
        state.aircraftPool[f.aircraftIndex].assignedFlightIndex = -1;
    for (int ci : f.crewIndices)
        state.crewPool[ci].assignedFlightIndex = -1;
    cout << "Рейс " << f.flightNumber << " завершён. ВС и экипаж свободны.\n";
}

static void runFlightMenu()
{
    while (true)
    {
        cout << "\n--- Рейсы (" << state.flightPool.size() << ") ---\n"
             << "1. Создать\n2. Показать\n3. Назначить ВС\n4. Назначить экипаж\n"
             << "5. Назначить гейт\n6. Открыть посадку\n7. Отправить\n8. Завершить\n0. Назад\n";
        int choice = askInt("Выбор: ");
        if (choice == 0)
            return;
        switch (choice)
        {
        case 1:
            createFlight();
            break;
        case 2:
            for (int i = 0; i < (int)state.flightPool.size(); ++i)
                printFlight(i);
            break;
        case 3:
            assignAircraft();
            break;
        case 4:
            assignCrew();
            break;
        case 5:
            assignGate();
            break;
        case 6:
            openBoarding();
            break;
        case 7:
            depart();
            break;
        case 8:
            completeFlight();
            break;
        default:
            cout << "Неизвестный пункт.\n";
        }
    }
}

static void registerPassenger()
{
    string passport = askText("Паспорт: ");
    string fullName = askText("ФИО: ");
    try
    {
        PassengerSlot slot{passenger(passport, fullName), passport, fullName};
        state.passengerPool.push_back(slot);
        cout << fullName << " зарегистрирован.\n";
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void assignPassengerToFlight()
{
    if (state.passengerPool.empty() || state.flightPool.empty())
    {
        cout << "Нужны пассажиры и рейсы.\n";
        return;
    }
    for (int i = 0; i < (int)state.passengerPool.size(); ++i)
        printPassenger(i);
    int pi = askInt("Индекс пассажира: ");
    if (pi < 0 || pi >= (int)state.passengerPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    if (state.passengerPool[pi].flightIndex >= 0)
    {
        cout << "Уже назначен.\n";
        return;
    }
    for (int i = 0; i < (int)state.flightPool.size(); ++i)
        printFlight(i);
    int fi = askInt("Индекс рейса: ");
    if (fi < 0 || fi >= (int)state.flightPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    if (state.flightPool[fi].departed)
    {
        cout << "Рейс отправлен.\n";
        return;
    }
    state.passengerPool[pi].flightIndex = fi;
    cout << state.passengerPool[pi].fullName << " на рейс " << state.flightPool[fi].flightNumber << "\n";
}

static void checkInPassenger()
{
    if (state.passengerPool.empty())
    {
        cout << "Пассажиров нет.\n";
        return;
    }
    for (int i = 0; i < (int)state.passengerPool.size(); ++i)
        printPassenger(i);
    int pi = askInt("Индекс пассажира: ");
    if (pi < 0 || pi >= (int)state.passengerPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    auto &p = state.passengerPool[pi];
    if (p.flightIndex < 0)
    {
        cout << "Не назначен на рейс.\n";
        return;
    }
    if (p.checkedIn)
    {
        cout << "Уже получил разрешение.\n";
        return;
    }
    try
    {
        p.person.completeCheckIn();
        p.checkedIn = true;
        cout << "Разрешение получено.\n";
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void boardPassenger()
{
    if (state.passengerPool.empty())
    {
        cout << "Пассажиров нет.\n";
        return;
    }
    for (int i = 0; i < (int)state.passengerPool.size(); ++i)
        printPassenger(i);
    int pi = askInt("Индекс пассажира: ");
    if (pi < 0 || pi >= (int)state.passengerPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    auto &p = state.passengerPool[pi];
    if (p.flightIndex < 0)
    {
        cout << "Не назначен на рейс.\n";
        return;
    }
    if (!p.checkedIn)
    {
        cout << "Сначала получить разрешние.\n";
        return;
    }
    if (p.boarded)
    {
        cout << "Уже на борту.\n";
        return;
    }
    if (!state.flightPool[p.flightIndex].boardingOpen)
    {
        cout << "Посадка не открыта.\n";
        return;
    }
    try
    {
        p.person.boardAircraft();
        p.boarded = true;
        cout << "На борту.\n";
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void showPassengersOnFlight()
{
    if (state.flightPool.empty())
    {
        cout << "Рейсов нет.\n";
        return;
    }
    for (int i = 0; i < (int)state.flightPool.size(); ++i)
        printFlight(i);
    int fi = askInt("Индекс рейса: ");
    if (fi < 0 || fi >= (int)state.flightPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    cout << "Пассажиры рейса " << state.flightPool[fi].flightNumber << ":\n";
    bool any = false;
    for (int i = 0; i < (int)state.passengerPool.size(); ++i)
        if (state.passengerPool[i].flightIndex == fi)
        {
            printPassenger(i);
            any = true;
        }
    if (!any)
        cout << "  (нет)\n";
}

static void runPassengerMenu()
{
    while (true)
    {
        cout << "\n--- Пассажиры (" << state.passengerPool.size() << ") ---\n"
             << "1. Регистрация\n2. Показать\n3. Назначить на рейс\n"
             << "4. Получить расрешение\n5. На борт\n6. Пассажиры рейса\n0. Назад\n";
        int choice = askInt("Выбор: ");
        if (choice == 0)
            return;
        switch (choice)
        {
        case 1:
            registerPassenger();
            break;
        case 2:
            for (int i = 0; i < (int)state.passengerPool.size(); ++i)
                printPassenger(i);
            break;
        case 3:
            assignPassengerToFlight();
            break;
        case 4:
            checkInPassenger();
            break;
        case 5:
            boardPassenger();
            break;
        case 6:
            showPassengersOnFlight();
            break;
        default:
            cout << "Неизвестный пункт.\n";
        }
    }
}

static void refuelAircraftAction()
{
    if (state.aircraftPool.empty())
    {
        cout << "ВС нет.\n";
        return;
    }
    for (int i = 0; i < (int)state.aircraftPool.size(); ++i)
        printAircraft(i);
    int ai = askInt("Индекс ВС: ");
    if (ai < 0 || ai >= (int)state.aircraftPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    double liters = askDouble("Литров: ");
    try
    {
        double cost = state.fuel.refuelAircraft(liters);
        cout << "Заправлен. Стоимость: " << cost << "\n";
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void deiceAircraftAction()
{
    if (state.aircraftPool.empty())
    {
        cout << "ВС нет.\n";
        return;
    }
    for (int i = 0; i < (int)state.aircraftPool.size(); ++i)
        printAircraft(i);
    int ai = askInt("Индекс ВС: ");
    if (ai < 0 || ai >= (int)state.aircraftPool.size())
    {
        cout << "Неверно.\n";
        return;
    }
    try
    {
        deicingService service("PAD-1", 2000.0);
        double liters = askDouble("Литров жидкости: ");
        bool done = service.deiceAircraft(state.aircraftPool[ai].plane, liters);
        cout << (done ? "Обработан.\n" : "Недостаточно жидкости.\n");
    }
    catch (const std::exception &e)
    {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

static void runGroundServicesMenu()
{
    while (true)
    {
        cout << "\n--- Наземные службы ---\n1. Заправка\n2. Противообледенение\n0. Назад\n";
        int choice = askInt("Выбор: ");
        if (choice == 0)
            return;
        switch (choice)
        {
        case 1:
            refuelAircraftAction();
            break;
        case 2:
            deiceAircraftAction();
            break;
        default:
            cout << "Неизвестный пункт.\n";
        }
    }
}

static void showSummary()
{
    cout << "\n=== Сводка ===\n";
    int freeA = 0, maintA = 0, busyA = 0;
    for (const auto &a : state.aircraftPool)
    {
        if (a.inMaintenance)
            ++maintA;
        else if (a.assignedFlightIndex >= 0)
            ++busyA;
        else
            ++freeA;
    }
    cout << "ВС: свободно " << freeA << ", в ТО " << maintA << ", на рейсах " << busyA << "\n";
    int freeC = 0, busyC = 0;
    for (const auto &c : state.crewPool)
    {
        if (c.assignedFlightIndex >= 0)
            ++busyC;
        else
            ++freeC;
    }
    cout << "Экипаж: свободно " << freeC << ", на рейсах " << busyC << "\n";
    for (int i = 0; i < (int)state.flightPool.size(); ++i)
        printFlight(i);
    int wait = 0, chk = 0, brd = 0;
    for (const auto &p : state.passengerPool)
    {
        if (p.boarded)
            ++brd;
        else if (p.checkedIn)
            ++chk;
        else
            ++wait;
    }
    cout << "Пассажиры: ожидают " << wait << ", check-in " << chk << ", на борту " << brd << "\n";
    data now;
    cout << "Системное время: " << now << "\n";
}

static void runReportsMenu()
{
    while (true)
    {
        cout << "\n--- Отчёты ---\n1. Сводка\n0. Назад\n";
        int choice = askInt("Выбор: ");
        if (choice == 0)
            return;
        if (choice == 1)
            showSummary();
        else
            cout << "Неизвестный пункт.\n";
    }
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    while (true)
    {
        cout << "\n=== Аэропорт Minsk National ===\n"
             << "ВС:" << state.aircraftPool.size()
             << " Рейсы:" << state.flightPool.size()
             << " Экипаж:" << state.crewPool.size()
             << " Пассажиры:" << state.passengerPool.size() << "\n"
             << "1. Парк ВС\n2. Экипаж\n3. Рейсы\n4. Пассажиры\n"
             << "5. Наземные службы\n6. Отчёты\n0. Выход\n";
        int choice = askInt("Выбор: ");
        if (choice == 0)
        {
            cout << "Завершение.\n";
            return 0;
        }
        switch (choice)
        {
        case 1:
            runAircraftMenu();
            break;
        case 2:
            runCrewMenu();
            break;
        case 3:
            runFlightMenu();
            break;
        case 4:
            runPassengerMenu();
            break;
        case 5:
            runGroundServicesMenu();
            break;
        case 6:
            runReportsMenu();
            break;
        default:
            cout << "Неизвестный пункт.\n";
        }
    }
}