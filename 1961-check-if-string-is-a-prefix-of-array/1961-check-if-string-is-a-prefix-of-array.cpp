class Solution {
/*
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
*/
/*
public:
    bool isPrefixString(string s, vector<string>& words){
        size_t i = 0;

        for(auto& word: words){
            if(word.size() > s.size() -i) return false;

            for(char ch: word){
                if(s[i] != ch) return false;
                ++i;
            }

            if(i == s.size()) return true;
        }
        return false;
    }
*/
public:
    bool isPrefixString(string s, vector<string>& words){
        size_t i=0;
        for(auto& word: words){
            if(s.compare(i, word.size(), word) != 0) return false;
            i += word.size();

            if(i == s.size()) return true;
        }
        return false;
    }

};