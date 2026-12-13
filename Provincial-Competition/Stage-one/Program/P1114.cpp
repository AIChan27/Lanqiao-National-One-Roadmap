#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

const int MAXN = 100005;
int first_pos[2 * MAXN]; 

int main() {

    freopen("../Datain/P1114.datain", "r", stdin);

    int n;
    cin >> n;
    
    // 初始化所有位置为 -2，表示未出现过。为什么不用 -1？因为 0 是合法位置
    fill(first_pos, first_pos + 2 * MAXN, -2); 
    
    int sum = 0; // 记录 1 的数量
    int ans = 0;
    
    // 初始化：空前缀和时，i=0, sum=0, key = 0 - 0 = 0
    // 偏移 N 后存入
    first_pos[0 + MAXN] = 0; 
    
    for (int i = 1; i <= n; i++) {
        int m;
        cin >> m;
        sum += m; // 累加 1 的个数
        
        // 计算核心魔法 key
        int key = 2 * sum - i; 
        
        // 加上偏移量 MAXN 防止负数
        int idx = key + MAXN; 
        
        if (first_pos[idx] == -2) {
            // 第一次遇到这个 key，记录其位置 i
            first_pos[idx] = i;
        } else {
            // 以前遇到过，计算区间长度，打擂台更新最大值
            ans = max(ans, i - first_pos[idx]);
        }
    }
    
    cout << ans << "\n";
    return 0;
}