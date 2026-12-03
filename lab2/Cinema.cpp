#include "Cinema.hpp"
#include <algorithm>
#include <iostream>
Cinema::Cinema()
    : m_name{ "" }
{
    std::cout << "Кинотеатр создан.\n";
}
Cinema::Cinema(std::string name, int hallNumber, int seats)
    : m_name{ name }
{
    AddHall(hallNumber, seats);
    std::cout << "Кинотеатр создан.\n";
}
Cinema::~Cinema()
{
    std::cout << "*Кинотеатр удален*\n";
}
bool Cinema::AddHall(int number, int seats)
{
    if (number <= 0 || seats <= 0 || m_halls.contains(number))
    {
        return false;
    }

    m_halls[number] = Hall{ number, seats };
    return true;
}
void Cinema::SetFilmToHall(int number, std::shared_ptr<Film>& film)
{
    auto hall = m_halls.find(number);
    if (hall != m_halls.end())
    {
        hall->second.SetFilm(film);
    }
    else
    {
        std::cout << "Зал не найден.\n";
    }
}
void Cinema::StartFilm(int number)
{
    auto hall = m_halls.find(number);
    if (hall != m_halls.end())
    {
        hall->second.StartFilm();
    }
    else
    {
        std::cout << "Зал не найден.\n";
    }
}
void Cinema::StopFilm(int number)
{
    auto hall = m_halls.find(number);
    if (hall != m_halls.end())
    {
        hall->second.StopFilm();
    }
    else
    {
        std::cout << "Зал не найден.\n";
    }
}
void Cinema::PrintInfo()
{
    std::cout << "Название кинотеатра: " << m_name << "\n";

    for (auto& [number, hall] : m_halls)
    {
        std::cout << "Кинозал №" << number << "\n";
        hall.PrintInfo();
    }
}
void Cinema::AddFilm(const std::shared_ptr<Film>& film)
{
    if (film)
    {
        m_films.push_back(film);
    }
}
void Cinema::PrintFilms() const
{
    for (const auto& film : m_films)
    {
        film->PrintInfo();
    }
}
std::size_t Cinema::CountFilmsForChildren() const
{
    return static_cast<std::size_t>(std::ranges::count_if(m_films,
        [this](const std::shared_ptr<Film>& film)
        {
            return film->GetAgeLimit() <= m_childAgeLimit;
        }));
}
const std::vector<std::shared_ptr<Film>>& Cinema::GetFilms() const
{
    return m_films;
}