class Cashier {
private:
    int freq;
    int disc;
    long long customerCount;
    unordered_map<int, int> priceMap;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        freq = n;
        disc = discount;
        customerCount = 0;
        priceMap.reserve(products.size() * 2);
        for (size_t i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        long long subtotal = 0;
        for (size_t j = 0; j < product.size(); j++) {
            subtotal += 1LL * priceMap[product[j]] * amount[j];
        }
        double total = static_cast<double>(subtotal);
        if (customerCount % freq == 0) {
            total = total * ((100.0 - disc) / 100.0);
        }
        return total;
    }
};