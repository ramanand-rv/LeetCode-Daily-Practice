class Cashier:
    def __init__(self, n: int, discount: int, products: list[int], prices: list[int]):
        self.n = n
        self.discount = discount
        self.customer_count = 0
        # Array indexed by product ID (max 200)
        self.price = [0] * 201

        # Map each product ID to its price
        for i in range(len(products)):
            self.price[products[i]] = prices[i]

    def getBill(self, product: list[int], amount: list[int]) -> float:
        self.customer_count += 1  # Increment customer counter first
        total = 0

        # Calculate the subtotal
        for i in range(len(product)):
            total += self.price[product[i]] * amount[i]

        # Apply discount if it's every n-th customer
        if self.customer_count % self.n == 0:
            # Use 100.0 to ensure floating-point division
            return total * (100 - self.discount) / 100.0

        return float(total)


# Your Cashier object will be instantiated and called as such:
# obj = Cashier(n, discount, products, prices)
# param_1 = obj.getBill(product,amount)
