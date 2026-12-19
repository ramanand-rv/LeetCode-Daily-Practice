class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string temp = "";

        for(auto &word: words){
            temp += word;

            if(temp.size() > s.size()) return false;
            if(temp == s) return true;
        }
        return false;
    }
};