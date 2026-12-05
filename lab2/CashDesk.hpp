#pragma once
#include "IPricePolicy.hpp"
#include <functional>
#include <memory>
class CashDesk
{
private:
    std::unique_ptr<IPricePolicy> m_policy;
    std::function<int(int)> m_priceRule{};
public:
    int CalculatePrice(int price) const;
    int CalculatePrice(int price, int count) const;
    CashDesk(std::unique_ptr<IPricePolicy> policy);
    void SetPolicy(std::unique_ptr<IPricePolicy> policy);
    void SetPriceRule(std::function<int(int)> rule);
};