#include<bits/stdc++.h>
#include<sstream>

using namespace std;
using ll = long long;
ll dp[505] = {0,};
vector<int> solution(string s) {
    vector<int> answer;
    memset(dp,0,sizeof(dp));
    string a = s.substr(1,s.size()-2);
    string curStr(a);
    //cout << curStr <<endl;
    //while(true) {
    
    int scnt = 0;
    while(!curStr.empty())
    {  
        auto front = curStr.find('{');
        auto back = curStr.find('}');
        int len = back-front-1;    
        auto cur = curStr.substr(front+1,len); 
        stringstream ss(cur);
        string token;
        int cnt = 0;
        ll sum_chk = 0;
        //cout << cur << endl;
        while(getline(ss,token,',')) {
            auto cur_int = stoi(token);
            sum_chk +=cur_int;
            cnt++;
        }        
        dp[cnt] = sum_chk;        
        curStr.erase(front, back-front+2);
        scnt++;
        // cout << curStr <<endl;
    }
    //answer.push_back(static_cast<int>(dp[1]));
    for(int i = 1; i <=scnt; i++){
        auto cval = static_cast<int>(dp[i]-dp[i-1]);
        answer.push_back(cval);
    }   
    return answer;
}
