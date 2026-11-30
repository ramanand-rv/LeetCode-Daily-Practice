class Cashier {
public:
    int n, discount, customerCount = 0;
    // Array indexed by product ID (max 200), initialized to 0
    int price[201] = {0};

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discount(discount) {
        // Map each product ID to its price using the array
        for (int i = 0; i < products.size(); ++i) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        customerCount++; // Increment customer counter first
        long long total = 0;

        // Calculate the subtotal
        for (int i = 0; i < product.size(); ++i) {
            total += (long long)price[product[i]] * amount[i];
        }

        // Apply discount if it's every n-th customer
        if (customerCount % n == 0) {
            // Multiply by float 100.0 to avoid integer division truncation
            return total * (100.0 - discount) / 100.0;
        }

        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */