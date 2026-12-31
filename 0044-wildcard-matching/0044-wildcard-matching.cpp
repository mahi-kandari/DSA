class Solution {
public:
    bool recursive(const string& s, const string& p,
                   int i, int j, vector<vector<int>>& dp){

        if(i < 0 and j < 0) return true;

        if(j < 0) return false;

        if(i < 0)
            return p[j] == '*' &&
                   recursive(s,p,i,j-1,dp);

        if(dp[i][j] != -1)
            return dp[i][j];

        if(s[i] == p[j] or p[j] == '?'){
            return dp[i][j] =
                recursive(s,p,i-1,j-1,dp);
        }
        else if(p[j] == '*'){
            return dp[i][j] =
                recursive(s,p,i-1,j,dp) or
                recursive(s,p,i,j-1,dp);
        }
        else{
            return dp[i][j] = false;
        }
    }

    bool tabulation(const string& s, const string& p){
        int n = s.size();
        int m = p.size();

        vector<vector<bool>> dp(
            n+1,vector<bool>(m+1,false)
        );

        dp[0][0] = true;

        // Empty source string
        for(int j=1; j<=m; j++){
            dp[0][j] =
                p[j-1] == '*' && dp[0][j-1];
        }

        for(int i=1; i<=n; i++){
            for(int j=1; j<=m; j++){

                if(s[i-1] == p[j-1] or p[j-1] == '?'){
                    dp[i][j] = dp[i-1][j-1];
                }
                else if(p[j-1] == '*'){
                    dp[i][j] = dp[i-1][j] or dp[i][j-1];
                }
                else{
                    dp[i][j] = false;
                }
            }
        }

        return dp[n][m];
    }

    bool isMatch(string s, string p){
        return tabulation(s,p);
    }
};