#pragma once
#include <array>
#include <cstddef>
#include <span>
enum class TicketCategory
{
    eChild,
    eRegular,
    eVip,
};
int GetTicketPrice(TicketCategory category);
int Total(std::span<const int> amounts);