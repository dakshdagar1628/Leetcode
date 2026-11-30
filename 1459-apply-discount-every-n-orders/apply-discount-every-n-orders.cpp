
class Cashier {
    int n, discount;
    int customers = 0;
    unordered_map<int, int> price;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;

        for (int i = 0; i < products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        double bill = 0;

        for (int i = 0; i < product.size(); i++) {
            bill += 1LL * price[product[i]] * amount[i];
        }

        customers++;

        if (customers % n == 0) {
            bill *= (100.0 - discount) / 100.0;
        }

        return bill;
    }
};
