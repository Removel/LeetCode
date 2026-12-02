#include <string>
#include <unordered_set>
using namespace std;

class Solution {
	public:
		int lengthOfLongestSubstring(string s) {
			string win = "";
			int left = 0;
			int size = s.size();
			int max = 0;
			if (size == 0) {
				return 0;
			}
			for (int i = 0; i < size; ++i) {
				while (win.find(s[i]) != string::npos) {
					win.erase(0, 1);
					++left;
				}
				if (max < i - left + 1) {
					max = i - left + 1;
				}
				win += s[i];
			}
			return max;
		}
};

//之后又来看：
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int maxLength = 0;
        int winStart = 0;
        unordered_set<char> record;
        for(int i=0;i<s.size();++i){
            if(record.count(s[i])){
                while(record.count(s[i])){
                    record.erase(s[winStart]);
                    winStart++;
                }
            }
            record.emplace(s[i]);
            maxLength=max(maxLength,i-winStart+1);
        }
        return maxLength;
    }
};

//换一种表现方法 
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int maxLength = 0;
        int winStart = 0;
        unordered_set<char> record;
        int index = 0;
        while(index < s.size()){
            if(record.count(s[index])){
                record.erase(s[winStart]);
                winStart++;
            }else{
                record.emplace(s[index]);
                maxLength=max(maxLength,index-winStart+1);
                index++;
            }
        }
        return maxLength;
    }
}; 
/*
为什么上面的方法都这么慢呢？
因为在cpp中不管对于find方法还是count方法，在底层执行运算都需要的时间比较久。
既然这里我们只需要知道过程中是否有重复字符，并且字符种类有限，那么我们直接使用bool数组即可
如下所示：
*/
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        bool record[128]={false};	//直接开辟128个bool空间，初始化为false，因为字符种类有限，所以可以使用
        int maxLength = 0;
        int start = 0;
        for(int i=0;i<s.size();++i){
            if(record[s[i]]){
                while(record[s[i]]){
                    record[s[start]]=false;	//因为使用的是bool数组，直接将对应位置的值置为false即可
                    start++;
                }
            }
            record[s[i]]=true;
            maxLength=max(maxLength,i-start+1);
        }
        return maxLength;
    }
};
