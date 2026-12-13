function replaceDigits(s: string): string {
    // Convert to array since strings are immutable in JS/TS
    const arr = s.split('');

    // Iterate through odd indices (the digit positions)
    for (let i = 1; i < arr.length; i += 2) {
        // Get the char code of the previous letter and the digit value
        const prevCharCode = arr[i - 1].charCodeAt(0);
        const shift = arr[i].charCodeAt(0) - '0'.charCodeAt(0);

        // Replace the digit with the shifted character
        arr[i] = String.fromCharCode(prevCharCode + shift);
    }

    return arr.join('');
}