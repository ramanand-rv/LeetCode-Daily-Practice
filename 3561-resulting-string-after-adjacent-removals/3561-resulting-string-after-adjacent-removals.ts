function resultingString(s: string): string {
    const stack: string[] = [];

    // Helper function to check if characters are consecutive
    const areConsecutive = (a: string, b: string): boolean => {
        const diff = Math.abs(a.charCodeAt(0) - b.charCodeAt(0));
        // 1 for normal neighbors (e.g., 'a' and 'b'), 25 for 'a' and 'z'
        return diff === 1 || diff === 25;
    };

    for (const c of s) {
        // If stack is not empty and top cancels with current char
        if (stack.length > 0 && areConsecutive(stack[stack.length - 1], c)) {
            stack.pop(); // Cancel the pair
        } else {
            stack.push(c); // Add to stack
        }
    }

    return stack.join('');
}