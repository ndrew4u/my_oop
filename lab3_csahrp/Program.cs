using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using lab3_csahrp;
class Program
{
    static T CalculateTotalPrice<T>(T firstPrice, T secondPrice) where T : INumber<T>
    {
        return firstPrice + secondPrice;
    }
    static int Total(ReadOnlySpan<int> prices)
    {
        int sum = 0;
        foreach (int price in prices)
            sum += price;
        return sum;
    }
    static void PrintAll<T>(IEnumerable<T> items)
    {
        foreach (T item in items)
        {
            Console.Write(item);
            Console.Write("; ");
        }
        Console.WriteLine();
    }
    static void Main()
    {
        CashDesk cashDesk = new CashDesk(new StandardPricePolicy());
        Console.WriteLine(cashDesk.CalculatePrice(100));
        cashDesk.SetPolicy(new DiscountPricePolicy());
        Console.WriteLine(cashDesk.CalculatePrice(100));
        Popcorn p1 = new Popcorn("Сырный", 150, 5);
        Popcorn p2 = new Popcorn("Сырный", 150, 3);
        Drink drink = new Drink("Кола", 100, 5);
        Combo combo = new Combo("Комбо", p1, drink, 50);
        Console.WriteLine(p1 == p2);
        Console.WriteLine((p1 + p2).StockCount);
        Console.WriteLine(CalculateTotalPrice(150, 100));
        Console.WriteLine(CalculateTotalPrice(150.5, 100.75));
        int[] ticketPrices = { 200, 350, 600 };
        Span<int> priceSpan = ticketPrices;
        Console.WriteLine("Сумма тарифов: " + Total(priceSpan));
        List<BaseProduct> products = new List<BaseProduct> { p1, drink, combo };
        PrintAll(products);
        LinkedList<string> sessions = new LinkedList<string>();
        sessions.AddLast("12:00 — Интерстеллар");
        sessions.AddLast("15:00 — Аватар");
        sessions.AddLast("18:00 — Начало");
        sessions.Remove("15:00 — Аватар");
        PrintAll(sessions);
        Cinema cinema = new Cinema("Мир", 1, 50);
        cinema.AddHall(2, 30);
        cinema.AddHall(3, 40);
        Film film1 = new Film("Интерстеллар", 169, 12);
        Film film2 = new Film("Аватар", 162, 12);
        Film film3 = new Film("Начало", 148, 16);
        Film film4 = new Film("Шрек", 90, 6);
        cinema.AddFilm(film1);
        cinema.AddFilm(film2);
        cinema.AddFilm(film3);
        cinema.AddFilm(film4);
        cinema.SetFilmToHall(2, film2);
        cinema.StartFilm(2);
        cinema.StopFilm(2);
        cinema.PrintInfo();
        List<Film> films = cinema.GetFilms();
        Console.WriteLine("Min / Max: " + films.Min(film => film.Minutes)
            + " / " + films.Max(film => film.Minutes));
        Console.WriteLine("MinBy / MaxBy: " + films.MinBy(film => film.Minutes)?.Name
            + " / " + films.MaxBy(film => film.Minutes)?.Name);
        List<string> names = films.Select(film => film.Name).ToList();
        Console.WriteLine("IndexOf / Contains: " + names.IndexOf("Аватар")
            + " / " + names.Contains("Аватар"));
        Console.WriteLine("Find: " + films.Find(film => film.AgeLimit <= 12)?.Name);
        Console.WriteLine("FirstOrDefault: " + films.FirstOrDefault(film => film.Minutes > 160)?.Name);
        List<Film> archive = films.ToList();
        List<Film> childrenFilms = films.Where(film => film.AgeLimit <= 12).ToList();
        archive.Remove(film2);
        childrenFilms.RemoveAll(film => film.Minutes < 100);
        films.Sort((first, second) => first.Minutes.CompareTo(second.Minutes));
        PrintAll(films.OrderBy(film => film.Name).Select(film => film.Name));
        PrintAll(films.Where(film => film.AgeLimit <= 12).Select(film => film.Name));
        Console.WriteLine("Any: " + films.Any(film => film.Minutes > 160));
        PrintAll(cinema.GetFilmsForChildren().Select(film => film.Name));
        int limit = 100;
        Func<Film, bool> longerThanLimit = film => film.Minutes > limit;
        limit = 160;
        Console.WriteLine("Захват переменной: " + films.Count(longerThanLimit));
        List<Payment> payments = new List<Payment>
        {
            new Cash(350), new Card(600, "4421"), new Waiver("Сотрудник кинотеатра")
        };
        foreach (Payment payment in payments)
        {
            switch (payment)
            {
                case Cash cash:
                    Console.WriteLine("Наличные: " + cash.Amount);
                    break;
                case Card card:
                    Console.WriteLine("Карта: " + card.Amount + " *" + card.LastDigits);
                    break;
                case Waiver waiver:
                    Console.WriteLine("Списание: " + waiver.Reason);
                    break;
            }
        }
        cashDesk.SetPolicy(new StandardPricePolicy());
        cashDesk.SetPriceRule(price => price - 50);
        Console.WriteLine("Func: " + cashDesk.CalculatePrice(350));
        cashDesk.SetPriceRule(price => price * 80 / 100);
        Console.WriteLine("Новое правило: " + cashDesk.CalculatePrice(350));
        PrintAll(ticketPrices);
        PrintAll(sessions);
    }
}
abstract record Payment;
sealed record Cash(int Amount) : Payment;
sealed record Card(int Amount, string LastDigits) : Payment;
sealed record Waiver(string Reason) : Payment;
