function firstMatchingIndex(s: string): number {
    const n = s.length;
    // Iterate only up to the middle to avoid redundant checks
    for (let i = 0; i <= Math.floor(n / 2); i++) {
        // Check if the character matches its mirrored counterpart
        if (s[i] === s[n - i - 1]) {
            return i; // Return the first matching index
        }
    }
    return -1; // Return -1 if no match is found
}