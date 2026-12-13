class Solution {
public:
    string replaceDigits(string s) {
        // Iterate through odd indices (the digit positions)
        for (size_t i = 1; i < s.size(); i += 2) {
            // Shift the previous letter by the digit value
            // s[i] is ASCII '0' + digit, so adding it and subtracting '0' gives the shift
            s[i] += s[i - 1] - '0';
        }
        return s;
    }
};