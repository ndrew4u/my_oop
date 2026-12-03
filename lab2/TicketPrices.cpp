#include "TicketPrices.hpp"
const std::array<int, 3> TICKET_PRICES{ 200, 350, 600 };
int GetTicketPrice(TicketCategory category)
{
    return TICKET_PRICES[static_cast<std::size_t>(category)];
}
int Total(std::span<const int> amounts)
{
    int sum{};
    for (const int amount : amounts)
    {
        sum += amount;
    }
    return sum;
}