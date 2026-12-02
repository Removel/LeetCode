#include <iostream>
#include <string>

using namespace std;

class Solution {
public:
    int myAtoi(string s) {
    /* 尝试代码部分，能过样例但是失败了
        string numStr;
        bool np=true;
        bool startCollect = false;
        //收集有效字符串:
        for(char c : s){
            if(c==' '){continue;}
            else if(c=='-'&&!startCollect){startCollect=true;np = false;}
            else if(c=='+'&&!startCollect){startCollect=true;continue;}
            else if(c=='0'&&!startCollect){startCollect=true;}
            else if(c<='9'&&c>='0'){numStr.push_back(c);}
            else break;
        }
        //字符串转化:
        int index = numStr.size()-1;
        int res = 0;
        int a=1;
        while(index>=0){
            if(np){
                if(INT_MAX-res < (numStr[index]-'0')*a){
                    return INT_MAX;
                }
                res += (numStr[index]-'0')*a;
            }
            else {
                if(INT_MIN-res > - (numStr[index]-'0')*a){
                    return INT_MIN;
                }
                res -= (numStr[index]-'0')*a;
            }
            if(INT_MAX/a>10){a*=10;}else return np?INT_MAX:INT_MIN;
            index--;
        }
        return res;
    */
   
    //按照题目提示来执行
    int index = 0;
    //1、跳过并丢弃前导空格
    while(s[index]==' '){
        index++;
    }
    //2、记录当前符号
    bool np = true;
    if(s[index]=='-'||s[index]=='+'){
        np=s[index]=='-'?false:true;
        index++;
    }
    //3、逐个扫描并累积大小：
    long long res=0;
    while(index<s.size()){
        if(s[index]>='0'&&s[index]<='9'){
            res = res * 10 + (s[index] - '0');
            index++;
            if(res>INT_MAX)return np?INT_MAX:INT_MIN;
        }else break;
    }
    if (!np) res = -res;
    return (int)res;
    }
};