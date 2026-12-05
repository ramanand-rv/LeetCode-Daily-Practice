class Solution {
private:
    // Check if characters are consecutive in the circular alphabet
    static bool areConsecutive(char a, char b) {
        int diff = a - b;
        if (diff < 0)
            diff = -diff; // Absolute difference
        return diff == 1 ||
               diff == 25; // 1 for normal neighbors, 25 for 'a' and 'z'
    }

public:
    string resultingString(string s) {
        string st;
        st.reserve(s.size()); // Preallocate memory for efficiency

        for (char c : s) {
            // If stack is not empty and top cancels with current char
            if (!st.empty() && areConsecutive(st.back(), c)) {
                st.pop_back(); // Cancel the pair
            } else {
                st.push_back(c); // Add to stack
            }
        }

        return st;
    }
};