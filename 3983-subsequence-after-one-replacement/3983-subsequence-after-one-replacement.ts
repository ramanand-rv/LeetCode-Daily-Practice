function canMakeSubsequence(s: string, t: string): boolean {
    let a = 0, b = 0;
    const n = s.length;

    for (const c of t) {
        // 1. Try matching without replacement
        if (a < n && c === s[a]) a++;
        
        // 2. a must be at least b + 1
        a = Math.max(a, b + 1);
        
        // 3. Try matching with one replacement available
        if (b < n && c === s[b]) b++;
        
        // 4. If a reaches the end, we successfully matched
        if (a === n) return true;
    }
    return false;
}