#include <cassert>
#include <vector>

using namespace std;

class Cashier {
    int prices[201] = {}, n, discount, count = 0;
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) : n(n), discount(discount) { for (int i = 0, m = products.size(); i < m; ++i) this->prices[products[i]] = prices[i]; }
    double getBill(vector<int> product, vector<int> amount) {
        long long subtotal = 0;
        for (int i = 0, m = product.size(); i < m; ++i) subtotal += prices[product[i]] * amount[i];
        if (++count < n) return subtotal;
        count = 0;
        return subtotal * (100 - discount) / 100.0;
    }
};

int main()
{
    vector<int> prices1 = {100, 200, 300, 400, 300, 200, 100};
    vector<int> products1 = {1, 2, 3, 4, 5, 6, 7};
    Cashier cashier(3, 50, products1, prices1);
    vector<int> product1 = {1, 2};
    vector<int> amount1 = {1, 2};
    assert(cashier.getBill(product1, amount1) == 500.0);
    vector<int> product2 = {3, 7};
    vector<int> amount2 = {10, 10};
    assert(cashier.getBill(product2, amount2) == 4000.0);
    vector<int> product3 = {1, 2, 3, 4, 5, 6, 7};
    vector<int> amount3 = {1, 1, 1, 1, 1, 1, 1};
    assert(cashier.getBill(product3, amount3) == 800.0);
    vector<int> product4 = {4};
    vector<int> amount4 = {10};
    assert(cashier.getBill(product4, amount4) == 4000.0);
    vector<int> product5 = {7, 3};
    vector<int> amount5 = {10, 10};
    assert(cashier.getBill(product5, amount5) == 4000.0);
    vector<int> product6 = {7, 5, 3, 1, 6, 4, 2};
    vector<int> amount6 = {10, 10, 10, 9, 9, 9, 7};
    assert(cashier.getBill(product6, amount6) == 7350.0);
    vector<int> product7 = {2, 3, 5};
    vector<int> amount7 = {5, 3, 2};
    assert(cashier.getBill(product7, amount7) == 2500.0);
    return 0;
}
