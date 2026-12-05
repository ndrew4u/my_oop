#include "CashDesk.hpp"
#include <utility>
int CashDesk::CalculatePrice(int price) const
{
    if (m_priceRule)
    {
        return m_priceRule(price);
    }
    return m_policy->CalculatePrice(price);
}
int CashDesk::CalculatePrice(int price, int count) const
{
    return CalculatePrice(price) * count;
}
CashDesk::CashDesk(std::unique_ptr<IPricePolicy> policy)
    : m_policy{ std::move(policy) }
{
}
void CashDesk::SetPolicy(std::unique_ptr<IPricePolicy> policy)
{
    m_policy = std::move(policy);
}
void CashDesk::SetPriceRule(std::function<int(int)> rule)
{
    m_priceRule = std::move(rule);
}