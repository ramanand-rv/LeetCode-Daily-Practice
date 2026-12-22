function minDeletion(s: string, k: number): number {
    const freq = new Array(26).fill(0);

    // Count frequency of each character
    for (const ch of s) {
        freq[ch.charCodeAt(0) - 97]++;
    }

    // Collect non-zero frequencies only
    const counts: number[] = [];
    for (const f of freq) {
        if (f > 0) counts.push(f);
    }

    // Sort ascending so least frequent characters come first
    counts.sort((a, b) => a - b);

    // Number of character types we must eliminate completely
    const d = counts.length - k;
    if (d <= 0) return 0; // Already have at most k distinct characters

    let ans = 0;
    // Remove the d least frequent character types entirely
    for (let i = 0; i < d; i++) {
        ans += counts[i];
    }
    return ans;
}