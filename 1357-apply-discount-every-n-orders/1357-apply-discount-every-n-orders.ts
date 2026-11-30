class Cashier {
    private n: number;
    private discount: number;
    private customerCount: number = 0;
    private price: number[];

    constructor(n: number, discount: number, products: number[], prices: number[]) {
        this.n = n;
        this.discount = discount;
        // Array indexed by product ID (max 200)
        this.price = new Array(201).fill(0);

        // Map each product ID to its price
        for (let i = 0; i < products.length; i++) {
            this.price[products[i]] = prices[i];
        }
    }

    getBill(product: number[], amount: number[]): number {
        this.customerCount++; // Increment customer counter first
        let total = 0;

        // Calculate the subtotal
        for (let i = 0; i < product.length; i++) {
            total += this.price[product[i]] * amount[i];
        }

        // Apply discount if it's every n-th customer
        if (this.customerCount % this.n === 0) {
            return (total * (100 - this.discount)) / 100;
        }

        return total;
    }
}

/**
 * Your Cashier object will be instantiated and called as such:
 * var obj = new Cashier(n, discount, products, prices)
 * var param_1 = obj.getBill(product,amount)
 */