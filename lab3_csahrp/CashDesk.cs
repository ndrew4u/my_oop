using System;
public class CashDesk
{
    private IPricePolicy m_policy;
    private Func<int, int>? m_priceRule;
    public CashDesk(IPricePolicy policy)
    {
        m_policy = policy;
    }
    public void SetPolicy(IPricePolicy policy)
    {
        m_policy = policy;
        m_priceRule = null;
    }
    public void SetPriceRule(Func<int, int> rule)
    {
        m_priceRule = rule;
    }
    public int CalculatePrice(int price)
    {
        if (m_priceRule != null)
            return m_priceRule(price);
        return m_policy.CalculatePrice(price);
    }
    public int CalculatePrice(int price, int count)
    {
        return CalculatePrice(price) * count;
    }
}