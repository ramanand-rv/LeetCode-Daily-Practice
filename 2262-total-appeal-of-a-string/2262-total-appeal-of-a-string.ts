function appealSum(s: string): number {
    const last: number[] = new Array(26).fill(0); // last position (1-based)
    let cur = 0;  // total appeal of substrings ending at current index
    let ans = 0;  // total appeal of all substrings

    for (let i = 0; i < s.length; i++) {
        const c = s.charCodeAt(i) - 97;
        // Substrings ending at i that gain a new distinct char 'c'
        cur += (i + 1) - last[c];
        ans += cur;
        last[c] = i + 1;
    }

    return ans;
}