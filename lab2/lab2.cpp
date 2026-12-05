#include <iostream>
#include <memory>
#include <clocale>
#include <array>
#include <algorithm>
#include <iterator>
#include <list>
#include <ranges>
#include <string>
#include <variant>
#include <vector>
#include "Popcorn.hpp"
#include "Drink.hpp"
#include "Combo.hpp"
#include "StandardPricePolicy.hpp"
#include "CashDesk.hpp"
#include "TicketPrices.hpp"
#include "Cinema.hpp"
struct Cash { int amount{}; };
struct Card { int amount{}; std::string lastDigits{}; };
struct Waiver { std::string reason{}; };
using Payment = std::variant<Cash, Card, Waiver>;
template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};
int main()
{
    std::setlocale(LC_ALL, "");
    std::array<int, 3> prices{ GetTicketPrice(TicketCategory::eChild),
        GetTicketPrice(TicketCategory::eRegular), GetTicketPrice(TicketCategory::eVip) };
    std::vector<int> order{ prices[0], prices[1], prices[1] };
    std::cout << "Сумма тарифов: " << Total(prices) << "; заказ: " << Total(order) << "\n";
    std::vector<std::unique_ptr<BaseProduct>> products;
    products.push_back(std::make_unique<Popcorn>("Попкорн", 150, 10));
    products.push_back(std::make_unique<Drink>("Кола", 100, 5));
    products.push_back(std::make_unique<Combo>("Комбо", std::make_shared<Popcorn>("Попкорн", 150, 10), std::make_shared<Drink>("Кола", 100, 5), 50));
    for (const auto& item : products)
    {
        std::cout << *item << "\n";
    }
    std::list<std::string> sessions{ "12:00", "15:00", "18:00" };
    auto session = std::ranges::find(sessions, std::string{ "15:00" });
    if (session != sessions.end())
    {
        sessions.erase(session);
    }
    Cinema cinema("Мир", 1, 50);
    cinema.AddHall(2, 30);
    auto film = std::make_shared<Film>("Аватар", 162, 12);
    cinema.AddFilm(film);
    cinema.AddFilm(std::make_shared<Film>("Интерстеллар", 169, 12));
    cinema.AddFilm(std::make_shared<Film>("Начало", 148, 16));
    cinema.AddFilm(std::make_shared<Film>("Шрек", 90, 6));
    cinema.SetFilmToHall(2, film);
    cinema.StartFilm(2);
    cinema.StopFilm(2);
    cinema.PrintInfo();
    std::cout << "Фильмов для детей: " << cinema.CountFilmsForChildren() << "\n";
    auto films = cinema.GetFilms();
    auto byDuration = [](const auto& a, const auto& b) { return a->GetMinutes() < b->GetMinutes(); };
    auto isForChildren = [](const auto& f) { return f->GetAgeLimit() <= 12; };
    auto nameOf = [](const auto& f) { return f->GetName(); };
    auto shortest = std::ranges::min_element(films, byDuration);
    auto longest = std::ranges::max_element(films, byDuration);
    std::cout << "Мин: " << (*shortest)->GetName() << "; макс: " << (*longest)->GetName() << "\n";
    auto found = std::ranges::find_if(films, isForChildren);
    if (found != films.end())
    {
        std::cout << "Найден: " << (*found)->GetName() << "\n";
    }
    std::vector<std::shared_ptr<Film>> archive, children;
    std::ranges::copy(films, std::back_inserter(archive));
    std::ranges::copy_if(films, std::back_inserter(children), isForChildren);
    std::cout << "Копии: " << archive.size() << ", " << children.size() << "\n";
    std::erase(archive, film);
    std::erase_if(children, [](const auto& f) { return f->GetMinutes() < 100; });
    std::cout << "После удаления: " << archive.size() << ", " << children.size() << "\n";
    std::ranges::sort(films, byDuration);
    std::vector<std::string> names;
    std::ranges::transform(films, std::back_inserter(names), nameOf);
    auto childrenNames = films | std::views::filter(isForChildren) | std::views::transform(nameOf);
    auto printAll = [](const auto& container) {
        for (const auto& item : container)
        {
            std::cout << item << "; ";
        }
        std::cout << "\n";
        };
    std::cout << "Сеансы: "; printAll(sessions);
    std::cout << "Сортировка: "; printAll(names);
    std::cout << "Детские фильмы: ";
    for (const auto& name : childrenNames)
    {
        std::cout << name << "; ";
    }
    std::cout << "\n";
    int limit = 100;
    auto byValue = [limit](const auto& f) { return f->GetMinutes() > limit; };
    auto byReference = [&limit](const auto& f) { return f->GetMinutes() > limit; };
    limit = 160;
    std::cout << "Захваты: " << std::ranges::count_if(films, byValue)
        << ", " << std::ranges::count_if(films, byReference) << "\n";
    std::cout << "Есть фильм длиннее 160 мин (1 — да): " << std::ranges::any_of(films, byReference) << "\n";
    std::vector<Payment> payments{ Cash{ 350 }, Card{ 600, "4421" }, Waiver{ "сотрудник" } };
    for (const Payment& payment : payments)
    {
        std::visit(Overloaded{
            [](const Cash& c) { std::cout << "Наличными: " << c.amount << "\n"; },
            [](const Card& c) { std::cout << "Картой *" << c.lastDigits << ": " << c.amount << "\n"; },
            [](const Waiver& w) { std::cout << "Списание: " << w.reason << "\n"; }
            }, payment);
    }
    CashDesk desk(std::make_unique<StandardPricePolicy>());
    desk.SetPriceRule([](int price) { return price - 50; });
    std::cout << "Цена: " << desk.CalculatePrice(350) << "\n";
    desk.SetPriceRule([](int price) { return price * 80 / 100; });
    std::cout << "Новая цена: " << desk.CalculatePrice(350) << "\n";
}