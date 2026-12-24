#include <cassert>
#include <queue>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> wordSet(wordList.cbegin(), wordList.cend());
        if (!wordSet.erase(endWord)) return 0;
        wordSet.erase(beginWord);
        unordered_set<string> front{beginWord}, back{endWord};
        for (int res = 2; !front.empty() && !back.empty(); ++res) {
            if (front.size() > back.size()) swap(front, back);
            unordered_set<string> next;
            for (string word : front) for (char& c : word) { const char original = c; for (char x = 'a'; x <= 'z'; ++x) { c = x; if (back.count(word)) return res; if (wordSet.erase(word)) next.insert(word); } c = original; }
            front = std::move(next);
        }
        return 0;
    }
};

int main()
{
    Solution s;
    vector<string> input1 = {"hot", "dot", "dog", "lot", "log", "cog"};
    assert(s.ladderLength("hit", "cog", input1) == 5);
    vector<string> input2 = {"hot", "dot", "dog", "lot", "log"};
    assert(s.ladderLength("hit", "cog", input2) == 0);
    return 0;
}
