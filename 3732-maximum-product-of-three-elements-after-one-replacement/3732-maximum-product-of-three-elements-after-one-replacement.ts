function maxProduct(nums: number[]): number {
    // Track the two largest absolute values
    let a = 0;
    let b = 0;

    for (let x of nums) {
        x = Math.abs(x); // We only care about magnitude
        
        // If x is larger than the current largest, shift the old largest to second largest
        if (x > a) {
            b = a;
            a = x;
        } 
        // Otherwise, check if it's larger than the second largest
        else if (x > b) {
            b = x;
        }
    }

    // The maximum product is the two largest magnitudes multiplied by 100,000
    return a * b * 100000;
}