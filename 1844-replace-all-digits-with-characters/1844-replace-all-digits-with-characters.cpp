class Solution {
public:
    string replaceDigits(string s) {

        for(int i=1; i<s.size(); i+=2){
            int x = s[i] - '0';
            char c = s[i-1];

            s[i] = c + x;

        }

        return s;
    }
};