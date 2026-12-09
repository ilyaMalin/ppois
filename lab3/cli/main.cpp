#include "aircraft.hpp"
#include "airTrafficController.hpp"
#include "airlinePartner.hpp"
#include "airport.hpp"
#include "airportSystem.hpp"
#include "analyticsReport.hpp"
#include "baggage.hpp"
#include "baggageClaim.hpp"
#include "boardingController.hpp"
#include "boardingPass.hpp"
#include "borderControlService.hpp"
#include "cabin.hpp"
#include "cargoManifest.hpp"
#include "cargoPlane.hpp"
#include "checkInDesk.hpp"
#include "cockpit.hpp"
#include "crewMember.hpp"
#include "crewScheduler.hpp"
#include "customsControl.hpp"
#include "data.hpp"
#include "deicingService.hpp"
#include "dispatchCenter.hpp"
#include "dutyFreeShop.hpp"
#include "emergencyResponse.hpp"
#include "enum.hpp"
#include "exceptions.hpp"
#include "fleetManager.hpp"
#include "flight.hpp"
#include "flightAttendant.hpp"
#include "flightSchedule.hpp"
#include "fuelDepot.hpp"
#include "gate.hpp"
#include "groundHandler.hpp"
#include "hangar.hpp"
#include "lostAndFound.hpp"
#include "lounge.hpp"
#include "maintenanceHangar.hpp"
#include "maintenanceRecord.hpp"
#include "noiseMonitor.hpp"
#include "parkingLot.hpp"
#include "passenger.hpp"
#include "passengerPlane.hpp"
#include "passportControl.hpp"
#include "pilot.hpp"
#include "plane.hpp"
#include "reservationSystem.hpp"
#include "runway.hpp"
#include "securityCheckpoint.hpp"
#include "securityManager.hpp"
#include "shuttleBus.hpp"
#include "slotCoordinator.hpp"
#include "terminal.hpp"
#include "ticket.hpp"
#include "timetable.hpp"
#include "transitDesk.hpp"
#include "vipService.hpp"
#include "weatherReport.hpp"

#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include <windows.h>

namespace
{
    struct InputClosed
    {
    };
    std::function<void()> update_operations;

    struct FlightRecord
    {
        std::string flight_number;
        std::string origin;
        std::string destination;
    };

    struct PassengerRecord
    {
        std::string passport;
        std::string full_name;
    };

    struct BaggageRecord
    {
        std::string tag_id;
        double weight_kg;
        double fee_at_ten;
    };

    struct AircraftRecord
    {
        std::string tail_number;
        std::string model;
        int max_seats;
        int max_weight_tons;
    };

    struct CrewRecord
    {
        std::string employee_id;
        std::string role;
        int hours_this_month;
    };

    std::string read_string(const std::string &prompt)
    {
        std::cout << prompt;
        if (update_operations)
            update_operations();
        std::string value;
        if (!std::getline(std::cin, value))
            throw InputClosed{};
        if (update_operations)
            update_operations();
        return value;
    }

    template <typename Number>
    Number read_number(const std::string &prompt, Number minimum, Number maximum)
    {
        while (true)
        {
            std::istringstream input(read_string(prompt));
            Number value;
            if ((input >> value) && (input >> std::ws).eof() && std::isfinite(static_cast<double>(value)) && value >= minimum && value <= maximum)
                return value;
            std::cout << "Введите число в диапазоне " << minimum << ".." << maximum << ".\n";
        }
    }

    int read_int(const std::string &prompt, int minimum = 0,
                 int maximum = std::numeric_limits<int>::max())
    {
        return read_number(prompt, minimum, maximum);
    }

    double read_amount(const std::string &prompt)
    {
        return read_number(prompt, 0.01, std::numeric_limits<double>::max());
    }

    void print_header(const std::string &text)
    {
        std::cout << "\n " << text << " \n";
    }

    const char *yes_no(bool value)
    {
        return value ? "да" : "нет";
    }

    template <typename T>
    int select_id(const std::map<int, T> &objects, const std::string &prompt)
    {
        const int id = read_int(prompt, 1);
        if (objects.find(id) == objects.end())
            throw std::runtime_error("Объект с таким номером не найден");
        return id;
    }

    using MenuAction = std::pair<std::string, std::function<void()>>;

    void run_menu(const std::string &title, const std::vector<MenuAction> &actions)
    {
        while (true)
        {
            print_header(title);
            for (std::size_t i = 0; i < actions.size(); ++i)
                std::cout << i + 1 << ". " << actions[i].first << "\n";
            std::cout << "0. Назад\n";
            const int choice = read_int("Выбор: ", 0, static_cast<int>(actions.size()));
            if (choice == 0)
                return;
            try
            {
                actions[choice - 1].second();
            }
            catch (const airportException &error)
            {
                std::cout << "Ошибка: " << error.what() << "\n";
            }
            catch (const std::exception &error)
            {
                std::cout << "Ошибка: " << error.what() << "\n";
            }
        }
    }
}

int main()
try
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    airport hub("MSQ", "Минск", 2);
    airportSystem system("AirportCLI", hub);
    timetable board("TODAY");
    flightSchedule schedule("WINTER-26");
    slotCoordinator slots("MSQ");
    weatherReport weather(10.0, 12, false);
    dispatchCenter dispatch("MainDispatch", hub, weather);
    runway main_runway("09L/27R", 3600);
    airTrafficController atc("MinskTower", 10);

    reservationSystem reservations;
    checkInDesk check_in("CHK-01");
    gate boarding_gate("G1", true);
    boardingController board_ctrl("BC-01");
    baggageClaim belt("BELT-01");
    lostAndFound lost_found("LF-01");
    lounge vip_lounge("BusinessLounge", 20);
    transitDesk transit("Transit-01", 45);
    shuttleBus shuttle("BUS-01", 40);
    vipService vip("VIP-MeetGreet", shuttle);
    groundHandler handler("GH-A", fuelDepot(50000.0, 1.15));
    fuelDepot depot(50000.0, 1.15);
    deicingService deicing("PAD-01", 10000.0);
    parkingLot parking("P1", 100, 5.0);
    noiseMonitor noise("NM-01", 85.0);

    maintenanceHangar mro_hangar("MRO-1", 4);
    fleetManager fleet("FleetOps", mro_hangar);
    fleet.addAircraft(aircraft("EW-450PO", "Embraer 195", 108, 50));

    crewScheduler scheduler("MainShift");
    scheduler.registerCrew(crewMember("EMP-01", "Пилот", 25));
    scheduler.registerCrew(crewMember("EMP-02", "Бортпроводник", 40));

    terminal term("T1", 10);
    dutyFreeShop shop("DutyFree-Main");
    borderControlService border("Border-1", passportControl("PP-1", false), customsControl("CUST-1"));
    securityManager security("ChiefSecurity");
    security.addCheckpoint(securityCheckpoint("SEC-A1"));

    airlinePartner partner("B2", "Belavia", 50000.0);

    std::map<int, FlightRecord> flights;
    std::map<int, PassengerRecord> passengers;
    std::map<int, BaggageRecord> baggages;
    std::map<int, AircraftRecord> fleet_aircraft;
    std::map<int, CrewRecord> crew_members;

    fleet_aircraft.emplace(1, AircraftRecord{"EW-450PO", "Embraer 195", 108, 50});
    crew_members.emplace(2, CrewRecord{"EMP-01", "Пилот", 25});
    crew_members.emplace(3, CrewRecord{"EMP-02", "Бортпроводник", 40});

    int next_id = 4;
    int total_flights = 0;
    int delayed_flights = 0;

    update_operations = [&] {};

    const auto print_flights = [&]
    {
        if (flights.empty())
        {
            std::cout << "Рейсы в списке отсутствуют.\n";
            return;
        }
        for (const auto &[id, item] : flights)
        {
            std::cout << "#" << id << " | Рейс " << item.flight_number << " | "
                      << item.origin << " -> " << item.destination
                      << " | Броней: " << reservations.bookedCount(item.flight_number) << "\n";
        }
    };

    const auto print_passengers = [&]
    {
        if (passengers.empty())
        {
            std::cout << "Пассажиры не зарегистрированы.\n";
            return;
        }
        for (const auto &[id, pax] : passengers)
        {
            std::cout << "#" << id << " | " << pax.full_name
                      << " | Паспорт: " << pax.passport << "\n";
        }
    };

    const auto print_crew = [&]
    {
        if (crew_members.empty())
        {
            std::cout << "Экипаж пуст.\n";
            return;
        }
        for (const auto &[id, member] : crew_members)
        {
            std::cout << "#" << id << " | " << member.employee_id
                      << " | Роль: " << member.role
                      << " | Налёт: " << member.hours_this_month << " ч\n";
        }
    };

    bool running = true;
    while (running)
    {
        print_header("Система управления аэропортом");
        std::cout << "1. Показать состояние рейсов и погоды\n"
                  << "2. Показать пассажиров, экипаж и флот\n"
                  << "3. Показать наземные службы и инфраструктуру\n"
                  << "4. Показать терминал, контроль и аналитику\n"
                  << "5. Задержать рейс и уведомить пассажиров\n"
                  << "6. Обновить погоду\n"
                  << "7. Провести посадку у гейта\n"
                  << "8. Рейсы и слоты\n"
                  << "9. Пассажиры и багаж\n"
                  << "10. Экипаж и флот\n"
                  << "11. Наземное обслуживание и контроль\n"
                  << "12. Биллинг и аналитика\n"
                  << "0. Выход\n";
        const int choice = read_int("Выбор: ");
        try
        {
            switch (choice)
            {
            case 1:
                print_header("Рейсы и погода");
                std::cout << "Погода безопасна для полётов: " << yes_no(weather.isSafeForOperations()) << "\n"
                          << "Задержанных рейсов по расписанию: " << board.countDelayedFlights() << "\n"
                          << "Недельный план рейсов: " << schedule.totalWeeklyFlights() << "\n";
                print_flights();
                break;
            case 2:
                print_header("Пассажиры, экипаж и флот");
                print_passengers();
                for (const auto &[id, bag] : baggages)
                {
                    std::cout << "Багаж #" << id << " | Бирка: " << bag.tag_id
                              << " | Вес: " << bag.weight_kg << " кг"
                              << " | Доплата (ставка 10): " << bag.fee_at_ten << "\n";
                }
                print_crew();
                for (const auto &[id, plane_item] : fleet_aircraft)
                {
                    std::cout << "ВС #" << id << " | Борт: " << plane_item.tail_number
                              << " | Модель: " << plane_item.model
                              << " | Мест: " << plane_item.max_seats
                              << " | Макс. масса: " << plane_item.max_weight_tons << " т\n";
                }
                break;
            case 3:
                print_header("Наземные службы и инфраструктура");
                std::cout << "ВПП 09L/27R поддерживает 100 т: " << yes_no(main_runway.supportsAircraftWeight(100)) << "\n"
                          << "Стыковка 100 -> 160 мин возможна: " << yes_no(transit.canMakeConnection(100, 160)) << "\n";
                break;
            case 4:
            {
                print_header("Терминал, контроль и аналитика");
                analyticsReport report("Сессия", std::max(1, total_flights), delayed_flights);
                std::cout << "Загруженность терминала: " << term.occupancyRatio() * 100.0 << "%\n"
                          << "Средний чек Duty Free: " << shop.averageReceipt() << "\n"
                          << "Тревог безопасности: " << yes_no(security.hasAnyAlert()) << "\n"
                          << "Макс. ожидание на досмотре: " << security.maxWaitMinutes() << " мин\n"
                          << "Пунктуальность: " << report.punctualityRate() << "% | " << report.summaryText() << "\n";
                break;
            }
            case 5:
            {
                print_header("Задержка рейса");
                const std::string num = read_string("Номер рейса: ");
                const int mins = read_int("Задержка (мин): ", 1);
                const int pax_count = read_int("Количество пассажиров для уведомления: ", 1);
                system.delayAndNotifyFlight(num, mins, pax_count);
                ++delayed_flights;
                std::cout << "Задержка зафиксирована, уведомления отправлены.\n";
                break;
            }
            case 6:
                print_header("Обновление погоды");
                {
                    const double vis = read_number("Видимость (км): ", 0.0, 100.0);
                    const int wind = read_int("Ветер (узлы): ", 0, 200);
                    const int storm = read_int("Штормовое предупреждение (1 — да, 0 — нет): ", 0, 1);
                    weather.updateConditions(vis, wind, storm != 0);
                    dispatch.refreshWeather(vis, wind, storm != 0);
                    std::cout << "Погода обновлена. Безопасно для полётов: "
                              << yes_no(weather.isSafeForOperations()) << "\n";
                }
                break;
            case 7:
            {
                print_header("Посадка у гейта");
                const std::string num = read_string("Номер рейса: ");
                const std::string passport = read_string("Номер паспорта: ");
                const std::string full_name = read_string("ФИО пассажира: ");
                const std::string seat = read_string("Место: ");
                flight f = board.findFlight(num);
                passenger pax(passport, full_name);
                pax.completeCheckIn();
                boarding_gate.releaseGate();
                boarding_gate.assignFlight(num);
                boardingPass bp("BP-" + num, "G1", seat);
                board_ctrl.processBoarding(f, boarding_gate, pax, bp);
                boarding_gate.releaseGate();
                std::cout << "Пассажир " << full_name << " прошёл посадку на рейс "
                          << f.getFlightNumber() << ".\n";
                break;
            }
            case 8:
                run_menu("Рейсы и слоты", {{"Добавить рейс", [&]
                                            {
                                                const std::string num = read_string("Номер рейса: ");
                                                const std::string from = read_string("Аэропорт вылета: ");
                                                const std::string to = read_string("Аэропорт прилёта: ");
                                                const int freq = read_int("Рейсов в неделю по маршруту: ", 0, 168);
                                                flight f(num, from, to);
                                                board.addFlight(f);
                                                system.scheduleFlight(f);
                                                schedule.setRouteFrequency(from + "-" + to, freq);
                                                const int id = next_id++;
                                                flights.emplace(id, FlightRecord{num, from, to});
                                                ++total_flights;
                                                std::cout << "Рейс " << f.getFlightNumber() << " добавлен. Номер: " << id << "\n";
                                            }},
                                           {"Запросить слот авиакомпании", [&]
                                            {
                                                const std::string code = read_string("Код авиакомпании: ");
                                                const int count = read_int("Количество слотов: ", 1);
                                                const int max_slots = read_int("Лимит слотов в хабе: ", 1);
                                                std::cout << "Слот выделен: " << yes_no(slots.requestSlot(code, count, max_slots)) << "\n";
                                            }},
                                           {"Освободить слоты авиакомпании", [&]
                                            {
                                                const std::string code = read_string("Код авиакомпании: ");
                                                const int count = read_int("Сколько слотов освободить: ", 1);
                                                slots.releaseSlots(code, count);
                                                std::cout << "Слоты освобождены.\n";
                                            }},
                                           {"Разрешить вылет", [&]
                                            {
                                                const std::string num = read_string("Номер рейса для вылета: ");
                                                flight f = board.findFlight(num);
                                                if (dispatch.clearFlightForDeparture(f, main_runway) && atc.authorizeTakeoff(main_runway, num))
                                                {
                                                    std::cout << "Вылет рейса " << f.getFlightNumber() << " разрешён.\n";
                                                    main_runway.freeRunway();
                                                    atc.releaseSectorSlot();
                                                }
                                                else
                                                {
                                                    std::cout << "Вылет не разрешён.\n";
                                                }
                                            }},
                                           {"Показать список", print_flights}});
                break;
            case 9:
                run_menu("Пассажиры и багаж", {{"Забронировать место", [&]
                                                {
                                                    const std::string num = read_string("Номер рейса: ");
                                                    const std::string seat = read_string("Место (например, 12A): ");
                                                    reservations.reserveSeat(num, seat);
                                                    std::cout << "Место " << seat << " забронировано. Всего броней: "
                                                              << reservations.bookedCount(num) << "\n";
                                                }},
                                               {"Отменить бронь места", [&]
                                                {
                                                    const std::string num = read_string("Номер рейса: ");
                                                    const std::string seat = read_string("Место: ");
                                                    reservations.cancelSeat(num, seat);
                                                    std::cout << "Бронь отменена. Осталось броней: "
                                                              << reservations.bookedCount(num) << "\n";
                                                }},
                                               {"Зарегистрировать пассажира и багаж", [&]
                                                {
                                                    const std::string passport = read_string("Номер паспорта (мин. 6 символов): ");
                                                    const std::string full_name = read_string("ФИО пассажира: ");
                                                    const std::string tag = read_string("Бирка багажа: ");
                                                    const double weight = read_number("Вес багажа (кг): ", 0.0, 1000.0);
                                                    passenger pax(passport, full_name);
                                                    baggage bag(tag, weight, 23.0);
                                                    check_in.checkInPassenger(pax, bag);
                                                    const double fee = bag.overweightFee(10.0);
                                                    const int pax_id = next_id++;
                                                    const int bag_id = next_id++;
                                                    passengers.emplace(pax_id, PassengerRecord{passport, full_name});
                                                    baggages.emplace(bag_id, BaggageRecord{tag, weight, fee});
                                                    std::cout << "Пассажир зарегистрирован. Номер: " << pax_id
                                                              << ", багаж #" << bag_id << ", доплата за перевес: " << fee << "\n";
                                                }},
                                               {"VIP-сопровождение и бизнес-зал", [&]
                                                {
                                                    const std::string passport = read_string("Номер паспорта: ");
                                                    const std::string full_name = read_string("ФИО пассажира: ");
                                                    const int vip_flag = read_int("Есть VIP-доступ (1 — да, 0 — нет): ", 0, 1);
                                                    passenger pax(passport, full_name);
                                                    std::cout << "VIP-сопровождение: " << yes_no(vip.escortVipPassenger(pax, vip_flag != 0))
                                                              << ", бизнес-зал: " << yes_no(vip_lounge.admitGuest(vip_flag != 0)) << "\n";
                                                }},
                                               {"Бюро находок", [&]
                                                {
                                                    const std::string desc = read_string("Описание вещи: ");
                                                    const int mode = read_int("1 — зарегистрировать, 2 — выдать: ", 1, 2);
                                                    if (mode == 1)
                                                    {
                                                        lost_found.registerLostItem(desc);
                                                        std::cout << "Вещь зарегистрирована.\n";
                                                    }
                                                    else
                                                    {
                                                        std::cout << "Вещь выдана: " << yes_no(lost_found.claimItem(desc)) << "\n";
                                                    }
                                                }},
                                               {"Показать список", print_passengers}});
                break;
            case 10:
                run_menu("Экипаж и флот", {{"Добавить ВС и проверить готовность", [&]
                                            {
                                                const std::string tail = read_string("Бортовой номер: ");
                                                const std::string model = read_string("Модель: ");
                                                const int seats = read_int("Количество мест: ", 1);
                                                const int max_tons = read_int("Макс. взлётная масса (т): ", 1);
                                                fleet.addAircraft(aircraft(tail, model, seats, max_tons));
                                                const int id = next_id++;
                                                fleet_aircraft.emplace(id, AircraftRecord{tail, model, seats, max_tons});
                                                const int dist = read_int("Дистанция проверки (км): ", 1);
                                                const int payload = read_int("Полезная нагрузка (т): ", 0);
                                                std::cout << "Готовых бортов во флоте: "
                                                          << fleet.readyAircraftCount(dist, payload) << "\n";
                                            }},
                                           {"Добавить сотрудника экипажа", [&]
                                            {
                                                const std::string emp_id = read_string("Табельный номер: ");
                                                const std::string role = read_string("Роль: ");
                                                const int hours = read_int("Налёт в этом месяце (ч): ", 0);
                                                const int flight_len = read_int("Длительность рейса для проверки смены (ч): ", 1);
                                                scheduler.registerCrew(crewMember(emp_id, role, hours));
                                                const int id = next_id++;
                                                crew_members.emplace(id, CrewRecord{emp_id, role, hours});
                                                std::cout << "Сотрудник добавлен. Номер: " << id
                                                          << ", доступно на смену: " << scheduler.availableCrewCount(flight_len) << "\n";
                                            }},
                                           {"Показать экипаж", print_crew}});
                break;
            case 11:
                run_menu("Наземное обслуживание и контроль", {{"Обслужить борт (топливо + багаж)", [&]
                                                               {
                                                                   const double liters = read_amount("Литров топлива: ");
                                                                   const int bags = read_int("Количество единиц багажа: ", 0);
                                                                   const double cost = handler.serviceFlight(liters, belt, bags);
                                                                   std::cout << "Стоимость топлива: " << cost << "\n";
                                                               }},
                                                              {"Антиобледенительная обработка", [&]
                                                               {
                                                                   const double needed = read_amount("Объём реагента (л): ");
                                                                   aircraft ac("EW-450PO", "Embraer 195", 108, 50);
                                                                   std::cout << "Обработка выполнена: " << yes_no(deicing.deiceAircraft(ac, needed)) << "\n";
                                                               }},
                                                              {"Парковка и замер шума", [&]
                                                               {
                                                                   const int action = read_int("1 — въезд, 2 — выезд: ", 1, 2);
                                                                   if (action == 1)
                                                                       std::cout << "Место выделено: " << yes_no(parking.parkVehicle()) << "\n";
                                                                   else
                                                                       std::cout << "К оплате: " << parking.exitVehicle(read_int("Часов на парковке: ", 0)) << "\n";
                                                                   const double db = read_number("Уровень шума (дБ): ", 0.0, 200.0);
                                                                   std::cout << "Норма шума соблюдена: " << yes_no(noise.recordMeasurement(db)) << "\n";
                                                               }},
                                                              {"Терминал, Duty Free и погранконтроль", [&]
                                                               {
                                                                   const int pax_in = read_int("Впустить пассажиров в терминал: ", 0);
                                                                   const bool admitted = term.admitPassengers(pax_in);
                                                                   std::cout << "Допуск в терминал: " << yes_no(admitted)
                                                                             << ", загруженность: " << term.occupancyRatio() * 100.0 << "%\n";
                                                                   const double sale = read_amount("Сумма покупки в Duty Free: ");
                                                                   const int tax_free = read_int("Tax-Free (1 — да, 0 — нет): ", 0, 1);
                                                                   std::cout << "Итого к оплате: " << shop.registerSale(sale, tax_free != 0) << "\n";
                                                                   const std::string doc = read_string("Паспорт для погранконтроля: ");
                                                                   const int months = read_int("Остаток срока действия паспорта (мес): ", 0);
                                                                   const double val = read_number("Декларируемая сумма (EUR): ", 0.0, std::numeric_limits<double>::max());
                                                                   const int decl = read_int("Есть товары для декларации (1 — да, 0 — нет): ", 0, 1);
                                                                   std::cout << "Пограничный контроль пройден: "
                                                                             << yes_no(border.clearPassengerEntry(doc, months, val, decl != 0)) << "\n";
                                                               }}});
                break;
            case 12:
                run_menu("Биллинг и аналитика", {{"Рассчитать счёт партнёра", [&]
                                                  {
                                                      const int tons = read_int("Масса ВС (т): ", 1);
                                                      const int hours = read_int("Часы обслуживания: ", 0);
                                                      const double total = system.settlePartnerInvoice(partner, tons, hours);
                                                      std::cout << "Счёт оплачен на сумму: " << total << "\n";
                                                  }},
                                                 {"Показать сводку аналитики", [&]
                                                  {
                                                      analyticsReport report("Сессия", std::max(1, total_flights), delayed_flights);
                                                      std::cout << "Пунктуальность: " << report.punctualityRate()
                                                                << "% | " << report.summaryText() << "\n";
                                                  }}});
                break;
            case 0:
                running = false;
                break;
            default:
                std::cout << "Неизвестная команда.\n";
                break;
            }
        }
        catch (const airportException &error)
        {
            std::cout << "Ошибка: " << error.what() << "\n";
        }
        catch (const std::exception &error)
        {
            std::cout << "Ошибка: " << error.what() << "\n";
        }
    }
    return 0;
}
catch (const InputClosed &)
{
    std::cout << "\nВвод завершён.\n";
    return 0;
}