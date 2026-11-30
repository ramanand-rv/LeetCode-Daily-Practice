struct Cashier {
    n: i32,
    discount: i32,
    customer_count: i32,
    price: [i32; 201],
}

impl Cashier {
    fn new(n: i32, discount: i32, products: Vec<i32>, prices: Vec<i32>) -> Self {
        let mut price = [0; 201]; // Array indexed by product ID
        
        // Map each product ID to its price
        for i in 0..products.len() {
            price[products[i] as usize] = prices[i];
        }
        
        Self {
            n,
            discount,
            customer_count: 0,
            price,
        }
    }
    
    fn get_bill(&mut self, product: Vec<i32>, amount: Vec<i32>) -> f64 {
        self.customer_count += 1; // Increment customer counter first
        let mut total: i64 = 0; // Use i64 to prevent overflow during multiplication
        
        // Calculate the subtotal
        for i in 0..product.len() {
            total += (self.price[product[i] as usize] as i64) * (amount[i] as i64);
        }
        
        // Apply discount if it's every n-th customer
        if self.customer_count % self.n == 0 {
            // Cast to f64 to ensure floating-point math
            (total as f64) * (100.0 - self.discount as f64) / 100.0
        } else {
            total as f64
        }
    }
}

/**
 * Your Cashier object will be instantiated and called as such:
 * let obj = Cashier::new(n, discount, products, prices);
 * let ret_1: f64 = obj.get_bill(product, amount);
 */