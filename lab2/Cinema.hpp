#pragma once
#include "Hall.hpp"
#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>
class Cinema
{
private:
    std::string m_name;
    std::map<int, Hall> m_halls;
    std::vector<std::shared_ptr<Film>> m_films;
    int m_childAgeLimit{ 12 };
public:
    Cinema();
    Cinema(std::string name, int hallNumber, int seats);
    ~Cinema();
    bool AddHall(int number, int seats);
    void SetFilmToHall(int number, std::shared_ptr<Film>& film);
    void StartFilm(int number);
    void StopFilm(int number);
    void PrintInfo();

    void AddFilm(const std::shared_ptr<Film>& film);
    void PrintFilms() const;
    std::size_t CountFilmsForChildren() const;
    const std::vector<std::shared_ptr<Film>>& GetFilms() const;
};