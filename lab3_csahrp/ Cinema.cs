using System;
using System.Collections.Generic;
using System.Linq;
namespace lab3_csahrp
{
    internal class Cinema
    {
        private string _name;
        private SortedDictionary<int, Hall> _halls;
        private List<Film> _films;
        private int _childrenAgeLimit = 12;
        public Cinema()
        {
            _name = "";
            _halls = new SortedDictionary<int, Hall>();
            _films = new List<Film>();
            Console.WriteLine("Кинотеатр создан!\n");
        }
        public Cinema(string newName, int newNumber, int newSeats) : this()
        {
            _name = newName;
            AddHall(newNumber, newSeats);
        }
        public void AddHall(int number, int seats)
        {
            if (number <= 0 || _halls.ContainsKey(number))
            {
                Console.WriteLine("Ошибка! Такой номер зала уже существует или указан неверно!\n");
                return;
            }
            _halls.Add(number, new Hall(number, seats));
        }
        public void AddFilm(Film film)
        {
            _films.Add(film);
        }
        public void SetFilmToHall(int number, Film newFilm)
        {
            if (_halls.ContainsKey(number))
                _halls[number].SetFilm(newFilm);
            else
                Console.WriteLine("Ошибка! Зал не найден!\n");
        }
        public void StartFilm(int number)
        {
            if (_halls.ContainsKey(number))
                _halls[number].StartFilm();
            else
                Console.WriteLine("Ошибка! Зал не найден!\n");
        }
        public void StopFilm(int number)
        {
            if (_halls.ContainsKey(number))
                _halls[number].StopFilm();
            else
                Console.WriteLine("Ошибка! Зал не найден!\n");
        }
        public void PrintFilms()
        {
            foreach (Film film in _films)
                film.PrintInfo();
        }
        public List<Film> GetFilms()
        {
            return _films.ToList();
        }
        public List<Film> GetFilmsForChildren()
        {
            return _films.Where(film => film.AgeLimit <= _childrenAgeLimit).ToList();
        }
        public void PrintInfo()
        {
            Console.WriteLine($"Название кинотеатра: {_name}\n");
            foreach (KeyValuePair<int, Hall> hall in _halls)
            {
                Console.WriteLine($"Зал №{hall.Key}");
                hall.Value.PrintInfo();
            }
        }
        public override string ToString()
        {
            string result = $"Название кинотеатра: {_name}\n";
            foreach (KeyValuePair<int, Hall> hall in _halls)
                result += hall.Value.ToString() + "\n";
            return result;
        }
    }
}