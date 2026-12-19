function isPrefixString(s: string, words: string[]): boolean {
    let i = 0;
    for (const word of words) {
        // Compare word with slice of s starting at i
        if (s.slice(i, i + word.length) !== word) return false;
        i += word.length;
        if (i === s.length) return true;
    }
    return false;
}