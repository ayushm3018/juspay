//1) Nearest Meeting Cell
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<int> getDistances(int start, int n, const vector<int>& edge) {
    vector<int> dist(n, -1);
    queue<int> q;
    
    q.push(start);
    dist[start] = 0;
    
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        
        int next = edge[curr];
        
        if (next != -1 && dist[next] == -1) { 
            dist[next] = dist[curr] + 1;
            q.push(next);
        }
    }
    return dist;
}

int nearestMeetingCell(int n, vector<int>& edge, int c1, int c2) {
    vector<int> dist1 = getDistances(c1, n, edge);
    vector<int> dist2 = getDistances(c2, n, edge);
    
    int minDist = 1e9;
    int ansNode = -1;
    
    for (int i = 0; i < n; i++) {
        
        if (dist1[i] != -1 && dist2[i] != -1) { 
            int totalDist = dist1[i] + dist2[i];
            if (totalDist < minDist) {
                minDist = totalDist;
                ansNode = i;
            }
        }
    }
    return ansNode;
}


//2) Maximum Weight Node
#include <iostream>
#include <vector>
using namespace std;

int maxWeightCell(int n, vector<int>& edge) {
    vector<long long> weight(n, 0);
    
    // Sab nodes ke incoming weights calculate kar
    for (int i = 0; i < n; i++) {
        int dest = edge[i];
        if (dest != -1) {
            weight[dest] += i; // Source node (i) ka index add kar
        }
    }
    
    long long maxWeight = -1;
    int maxNode = 0;
    
    for (int i = 0; i < n; i++) {
        // Naya max mila, ya equal mila par index bada hai
        if (weight[i] > maxWeight || (weight[i] == maxWeight && i > maxNode)) {
            maxWeight = weight[i];
            maxNode = i;
        }
    }
    return maxNode;
}

//3) Largest Sum Cycle
#include <iostream>
#include <vector>
using namespace std;

void dfs(int curr, const vector<int>& edge, vector<bool>& vis, vector<bool>& pathVis, long long& maxSum) {
    vis[curr] = true;
    pathVis[curr] = true;
    
    int nextNode = edge[curr];
    if (nextNode != -1) {
        if (!vis[nextNode]) {
            dfs(nextNode, edge, vis, pathVis, maxSum);
        } 
        // Cycle detect ho gayi (node already current path mein hai)
        else if (pathVis[nextNode]) { 
            long long tempSum = 0;
            int tempNode = nextNode;
            // Cycle trace karke sum nikal
            do {
                tempSum += tempNode;
                tempNode = edge[tempNode];
            } while (tempNode != nextNode);
            
            maxSum = max(maxSum, tempSum);
        }
    }
    pathVis[curr] = false; // Backtrack
}

long long largestSumCycle(int n, vector<int>& edge) {
    long long maxSum = -1;
    vector<bool> vis(n, false), pathVis(n, false);
    
    for (int i = 0; i < n; i++) {
        if (!vis[i]) {
            dfs(i, edge, vis, pathVis, maxSum);
        }
    }
    return maxSum;
}

//4) Rune Transformation Power

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

void solveRune(string s) {
    int totalX = 0, countXSeg = 0, countYSeg = 0;
    int minXSeg = 1e9;
    bool hasMultiY = false;
    int n = s.length();
    
    for (int i = 0; i < n;) {
        if (s[i] == 'X') {
            int len = 0;
            while (i < n && s[i] == 'X') {
                len++;
                totalX++;
                i++;
            }
            countXSeg++;
            minXSeg = min(minXSeg, len); // Sabse chota X segment yaad rakh
        } else {
            int len = 0;
            while (i < n && s[i] == 'Y') {
                len++;
                i++;
            }
            if (len > 1) hasMultiY = true;
            countYSeg++;
        }
    }
    
    // Agar hum optimally sab X uda sakte hain
    if (countXSeg <= countYSeg || hasMultiY) {
        cout << totalX << "\n";
    } else {
        cout << totalX - minXSeg << "\n";
    }
}

int main() {
    string s;
    cin >> s;
    solveRune(s);
    return 0;
}

//5) City of Gridopolis
#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;
    string r1, r2;
    cin >> r1 >> r2;
    
    int ans = 0;
    
    for (int i = 1; i < n - 1; i++) {
        // Agar row 2 mein ek single dot hai, jiske aaju-baaju X hain,
        // aur row 1 mein continuously open raasta hai.
        if (r2[i] == '.' && r2[i-1] == 'X' && r2[i+1] == 'X' &&
            r1[i] == '.' && r1[i-1] == '.' && r1[i+1] == '.') {
            ans++;
        }
        // Same logic flipped for row 1
        if (r1[i] == '.' && r1[i-1] == 'X' && r1[i+1] == 'X' &&
            r2[i] == '.' && r2[i-1] == '.' && r2[i+1] == '.') {
            ans++;
        }
    }
    
    cout << ans << "\n";
    return 0;
}

//6) The Kingdom's Rebellion
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<vector<int>> children(n + 1);
    vector<int> status(n + 1);
    
    for (int i = 1; i <= n; i++) {
        int parent, isRebellious;
        cin >> parent >> isRebellious;
        
        status[i] = isRebellious;
        if (parent != -1) {
            children[parent].push_back(i);
        }
    }
    
    bool found = false;
    for (int i = 1; i <= n; i++) {
        // Agar node rebellious hai
        if (status[i] == 1) { 
            bool hasLoyalChild = false;
            for (int child : children[i]) {
                if (status[child] == 0) {
                    hasLoyalChild = true;
                    break;
                }
            }
            
            // Agar koi loyal child nahi mila, toh print kar
            if (!hasLoyalChild) {
                cout << i << " ";
                found = true;
            }
        }
    }
    
    if (!found) cout << -1;
    cout << "\n";
    return 0;
}

//7) Parcel Count Maximization
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int solveParcels(int n, vector<int>& p) {
    // Array ko sort kar aur duplicates hata de
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    
    int maxSameParcels = 0;
    int j = 0;
    int uniqueCount = p.size();
    
    // Sliding window logic
    for (int i = 0; i < uniqueCount; i++) {
        // Window ko tab tak aage bada jab tak values range (n-1) ke andar hain
        while (j < uniqueCount && p[j] - p[i] <= n - 1) {
            j++;
        }
        maxSameParcels = max(maxSameParcels, j - i);
    }
    
    return maxSameParcels;
}

int main() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int i = 0; i < n; i++) cin >> p[i];
    
    cout << solveParcels(n, p) << "\n";
    return 0;
}

//8) Data Server Storage Consolidation
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int minMovesToConsolidate(int n, vector<int>& servers) {
    sort(servers.begin(), servers.end());
    
    int minMoves = n; // Worst case mein sabko move karna padega
    int j = 0;
    
    // Sliding window
    for (int i = 0; i < n; i++) {
        // Check kar kitne servers ek n-size ki continuous window mein fit hote hain
        while (j < n && servers[j] - servers[i] <= n - 1) {
            j++;
        }
        
        int serversInPlace = j - i;
        int movesNeeded = n - serversInPlace;
        minMoves = min(minMoves, movesNeeded);
    }
    
    return minMoves;
}

int main() {
    int n;
    cin >> n;
    vector<int> servers(n);
    for (int i = 0; i < n; i++) cin >> servers[i];
    
    cout << minMovesToConsolidate(n, servers) << "\n";
    return 0;
}

//9) Power Distribution Network
#include <iostream>
#include <vector>
using namespace std;
// Note: Yeh modular architecture hai tree queries handle karne ke liye.

const int MAXN = 100005;
const int LOG = 18;

vector<pair<int, int>> adj[MAXN];
int up[MAXN][LOG], depth[MAXN], tin[MAXN], tout[MAXN], timer;
long long distToRoot[MAXN], parentEdge[MAXN];
long long bit[MAXN];
int N;

void addBit(int idx, long long val) {
    for (; idx <= N; idx += idx & -idx) bit[idx] += val;
}
long long queryBit(int idx) {
    long long sum = 0;
    for (; idx > 0; idx -= idx & -idx) sum += bit[idx];
    return sum;
}
void rangeAdd(int l, int r, long long val) {
    addBit(l, val);
    addBit(r + 1, -val);
}

void dfs(int node, int parent, int weight) {
    tin[node] = ++timer;
    parentEdge[node] = weight;
    distToRoot[node] = distToRoot[parent] + weight;
    depth[node] = depth[parent] + 1;
    
    up[node][0] = parent == 0 ? node : parent;
    for (int i = 1; i < LOG; i++) {
        up[node][i] = up[up[node][i - 1]][i - 1];
    }
    
    for (auto edge : adj[node]) {
        if (edge.first != parent) {
            dfs(edge.first, node, edge.second);
        }
    }
    tout[node] = timer;
}

int getLCA(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int i = 0; i < LOG; i++) {
        if ((diff >> i) & 1) u = up[u][i];
    }
    if (u == v) return u;
    for (int i = LOG - 1; i >= 0; i--) {
        if (up[u][i] != up[v][i]) {
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}

long long getCurrDist(int node) {
    return distToRoot[node] + queryBit(tin[node]);
}



//10) Building Distance Analysis
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long solveBuildingDistances(int n, int m, vector<vector<int>>& grid) {
    const int MAX_TYPES = 100005;
    vector<vector<int>> xCoords(MAX_TYPES), yCoords(MAX_TYPES);
    int maxType = 0;
    
    // Grid scan karke X aur Y ko unke type ke array mein dal de
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int type = grid[i][j];
            xCoords[type].push_back(i);
            yCoords[type].push_back(j);
            maxType = max(maxType, type);
        }
    }
    
    long long totalDistance = 0;
    
    // Har building type ke liye distance nikal
    for (int t = 1; t <= maxType; t++) {
        int k = xCoords[t].size();
        if (k <= 1) continue;
        
        sort(xCoords[t].begin(), xCoords[t].end());
        sort(yCoords[t].begin(), yCoords[t].end());
        
        // 1D distance sum formula dono dimensions pe apply kar
        for (int i = 0; i < k; i++) {
            long long leftCount = i;
            long long rightCount = k - 1 - i;
            
            // X-axis ka contribution
            totalDistance += xCoords[t][i] * leftCount;
            totalDistance -= xCoords[t][i] * rightCount;
            
            // Y-axis ka contribution
            totalDistance += yCoords[t][i] * leftCount;
            totalDistance -= yCoords[t][i] * rightCount;
        }
    }
    
    return totalDistance;
}

// Q12: Traffic Toll & Q21: Cloud BW Pricing
#include <iostream>
#include <map>
using namespace std;

void solveInfiniteTree() {
    int q;
    cin >> q;
    
    // Edge (u, v) ka toll/fee store karne ke liye map
    map<pair<long long, long long>, long long> edgeCost;
    long long totalAnswer = 0;
    
    while (q--) {
        int type;
        long long u, v, val;
        cin >> type >> u >> v >> val; // type 2 mein val ignore hoga
        
        long long sum = 0;
        
        // Jab tak dono nodes ek point par nahi milte
        while (u != v) {
            if (u > v) {
                if (type == 1) edgeCost[{u, u / 2}] += val; // Update
                else sum += edgeCost[{u, u / 2}];           // Query
                u /= 2; // Parent pe ja
            } else {
                if (type == 1) edgeCost[{v, v / 2}] += val;
                else sum += edgeCost[{v, v / 2}];
                v /= 2; // Parent pe ja
            }
        }
        
        if (type == 2) {
            totalAnswer += sum;
        }
    }
    cout << totalAnswer << "\n";
}

//Q14: Social Distancing, Q16: Solar Panels, Q22: Drone Recharging
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Check karta hai ki kya 'D' distance maintain karke placement possible hai
bool isPossible(long long D, const vector<pair<long long, long long>>& intervals) {
    long long lastPlaced = -1e18; // Bahut choti value
    
    for (auto& interval : intervals) {
        // Try kar ki naya point jitna jaldi ho sake place kare
        long long nextPlace = max(interval.first, lastPlaced + D);
        
        // Agar interval ke bahar nikal gaya, toh impossible
        if (nextPlace > interval.second) return false;
        
        lastPlaced = nextPlace;
    }
    return true;
}

long long solveIntervalSpacing(int n, vector<pair<long long, long long>>& intervals) {
    sort(intervals.begin(), intervals.end()); // Intervals ko start time se sort kar
    
    long long low = 0, high = 1e14; // Constraints ke hisaab se max high
    long long bestDist = 0;
    
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        
        if (isPossible(mid, intervals)) {
            bestDist = mid; // Ye distance possible hai, bada try kar
            low = mid + 1;
        } else {
            high = mid - 1; // Possible nahi hai, chota distance try kar
        }
    }
    return bestDist;
}

//Q18: City Block Partition & Q19: Vineyard Partition
#include <iostream>
#include <vector>
using namespace std;

void dfs(int curr, int parent, int consecutiveZeros, int M, 
         const vector<vector<int>>& adj, const vector<int>& isSafe, int& validLeaves) {
             
    // Agar hazardous (0) hai toh badha, safe (1) hai toh 0 kar de
    if (isSafe[curr] == 0) consecutiveZeros++;
    else consecutiveZeros = 0;
    
    // Agar M se zyada lagataar khatra ho gaya, toh aage mat ja
    if (consecutiveZeros > M) return;
    
    bool isLeaf = true;
    for (int neighbor : adj[curr]) {
        if (neighbor != parent) {
            isLeaf = false;
            dfs(neighbor, curr, consecutiveZeros, M, adj, isSafe, validLeaves);
        }
    }
    
    // Agar yeh end node (leaf) hai, toh count badha
    if (isLeaf) validLeaves++;
}



//Q11: Network Technician's Mission
#include <iostream>
#include <vector>
using namespace std;

void dfs(int curr, int parent, int consecutiveZeros, int M, 
         const vector<vector<int>>& adj, const vector<int>& isSafe, int& validLeaves) {
             
    // 0 hai toh khatra badha, 1 hai toh reset kar
    if (isSafe[curr] == 0) consecutiveZeros++;
    else consecutiveZeros = 0;
    
    // Agar khatra M se cross ho gaya, wapas mud ja
    if (consecutiveZeros > M) return;
    
    bool isLeaf = true;
    for (int neighbor : adj[curr]) {
        if (neighbor != parent) {
            isLeaf = false;
            dfs(neighbor, curr, consecutiveZeros, M, adj, isSafe, validLeaves);
        }
    }
    
    // Agar aage koi rasta nahi hai (leaf node), toh count badha
    if (isLeaf) validLeaves++;
}

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    
    vector<int> isSafe(n + 1);
    for (int i = 1; i <= n; i++) cin >> isSafe[i];
    
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < k; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    int validLeaves = 0;
    dfs(1, 0, 0, m, adj, isSafe, validLeaves);
    
    cout << validLeaves << "\n";
    return 0;
}

//Q12 & Q21: Smart City Traffic Toll / Cloud Network BW Pricing
#include <iostream>
#include <map>
using namespace std;

int main() {
    int q;
    cin >> q;
    
    // Edge store karne ke liye map. Always store (bada_node, chota_node)
    map<pair<long long, long long>, long long> edgeCost;
    long long totalQuerySum = 0;
    
    while (q--) {
        int type;
        long long u, v, val;
        cin >> type >> u >> v >> val; 
        
        long long currentPathSum = 0;
        
        // Jab tak u aur v ek hi node (LCA) par nahi aa jate
        while (u != v) {
            if (u > v) {
                if (type == 1) edgeCost[{u, u / 2}] += val;
                else currentPathSum += edgeCost[{u, u / 2}];
                u /= 2; // Move up
            } else {
                if (type == 1) edgeCost[{v, v / 2}] += val;
                else currentPathSum += edgeCost[{v, v / 2}];
                v /= 2; // Move up
            }
        }
        
        if (type == 2) {
            totalQuerySum += currentPathSum;
        }
    }
    cout << totalQuerySum << "\n";
    return 0;
}

//Q14, Q16, & Q22: Social Distancing / Solar Panel / Drone Recharging
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Check kar kya hum 'D' distance maintain kar sakte hain
bool canPlace(long long D, const vector<pair<long long, long long>>& intervals) {
    long long lastPlaced = -1e18; // Start with a very small number
    
    for (const auto& interval : intervals) {
        // Ya toh interval ke start mein place kar, ya pichle point se D distance baad
        long long nextPos = max(interval.first, lastPlaced + D);
        
        if (nextPos > interval.second) return false; // Interval se bahar chala gaya
        
        lastPlaced = nextPos;
    }
    return true;
}

int main() {
    int n;
    cin >> n;
    vector<pair<long long, long long>> intervals(n);
    for (int i = 0; i < n; i++) {
        cin >> intervals[i].first >> intervals[i].second;
    }
    
    sort(intervals.begin(), intervals.end());
    
    long long low = 0, high = 1e14; // Max possible answer
    long long ans = 0;
    
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (canPlace(mid, intervals)) {
            ans = mid;
            low = mid + 1; // Aur bada distance try kar
        } else {
            high = mid - 1; // Distance chota kar
        }
    }
    cout << ans << "\n";
    return 0;
}

//Q15: Corporate Restructuring
#include <iostream>
#include <vector>
#include <set>
using namespace std;

void countLoyal(int curr, const vector<vector<int>>& children, const vector<int>& status, vector<int>& loyalCount) {
    if (status[curr] == 0) loyalCount[curr] = 1;
    
    for (int child : children[curr]) {
        countLoyal(child, children, status, loyalCount);
        loyalCount[curr] += loyalCount[child];
    }
}

int main() {
    int n;
    cin >> n;
    
    vector<vector<int>> children(n + 1);
    vector<int> parent(n + 1);
    vector<int> status(n + 1);
    
    for (int i = 1; i <= n; i++) {
        int p, isRebellious;
        cin >> p >> isRebellious;
        parent[i] = p;
        status[i] = isRebellious;
        if (p != -1) children[p].push_back(i);
    }
    
    vector<int> loyalCount(n + 1, 0);
    // Assuming root is 1 for simplicity, find actual root if needed
    countLoyal(1, children, status, loyalCount);
    
    set<int> toRemove;
    for (int i = 1; i <= n; i++) {
        if (status[i] == 1 && loyalCount[i] == 0) {
            toRemove.insert(i);
        }
    }
    
    vector<int> ans;
    while (!toRemove.empty()) {
        int curr = *toRemove.begin(); // Hamesha smallest ID pehle
        toRemove.erase(toRemove.begin());
        ans.push_back(curr);
        
        int p = parent[curr];
        for (int child : children[curr]) {
            parent[child] = p;
            if (p != -1) children[p].push_back(child);
        }
        children[curr].clear();
        
        // Agar parent ab akela pad gaya aur rebellious hai, toh wo bhi remove ho sakta hai
        if (p != -1 && status[p] == 1 && loyalCount[p] == 0) {
            toRemove.insert(p);
        }
    }
    
    if (ans.empty()) cout << -1;
    else for (int x : ans) cout << x << " ";
    cout << "\n";
    return 0;
}
//Q18 & Q19: City Block / Vineyard Partition
#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;
    string r1, r2;
    cin >> r1 >> r2;
    
    int ans = 0;
    for (int i = 1; i < n - 1; i++) {
        // Pattern: Ek row mein lagatar 3 '.' aur dusri row mein bich mein '.' aur aaju-baaju 'X'
        if (r2[i] == '.' && r2[i-1] == 'X' && r2[i+1] == 'X' &&
            r1[i] == '.' && r1[i-1] == '.' && r1[i+1] == '.') {
            ans++;
        }
        if (r1[i] == '.' && r1[i-1] == 'X' && r1[i+1] == 'X' &&
            r2[i] == '.' && r2[i-1] == '.' && r2[i+1] == '.') {
            ans++;
        }
    }
    cout << ans << "\n";
    return 0;
}

//Q13, Q17, & Q20: Data Network / Power Grid / ISP Cable
#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 100005;
const int LOG = 18;

vector<pair<int, long long>> adj[MAXN];
int up[MAXN][LOG], depth[MAXN], tin[MAXN], tout[MAXN], timer;
long long distToRoot[MAXN], parentEdge[MAXN];
long long bit[MAXN];
int n;

void updateBit(int idx, long long val) {
    for (; idx <= n; idx += idx & -idx) bit[idx] += val;
}

long long queryBit(int idx) {
    long long sum = 0;
    for (; idx > 0; idx -= idx & -idx) sum += bit[idx];
    return sum;
}

void rangeUpdate(int l, int r, long long val) {
    updateBit(l, val);
    updateBit(r + 1, -val);
}

void dfs(int curr, int p, long long weight) {
    tin[curr] = ++timer;
    parentEdge[curr] = weight;
    distToRoot[curr] = distToRoot[p] + weight;
    depth[curr] = depth[p] + 1;
    
    up[curr][0] = (p == 0) ? curr : p;
    for (int i = 1; i < LOG; i++) {
        up[curr][i] = up[up[curr][i - 1]][i - 1];
    }
    
    for (auto edge : adj[curr]) {
        if (edge.first != p) dfs(edge.first, curr, edge.second);
    }
    tout[curr] = timer;
}

int getLCA(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int i = 0; i < LOG; i++) {
        if ((diff >> i) & 1) u = up[u][i];
    }
    if (u == v) return u;
    for (int i = LOG - 1; i >= 0; i--) {
        if (up[u][i] != up[v][i]) {
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}

long long getRealTimeDist(int u) {
    return distToRoot[u] + queryBit(tin[u]);
}

int main() {
    int root, m;
    cin >> n >> root >> m;
    
    for (int i = 0; i < m; i++) {
        int u, v; long long w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    
    dfs(root, 0, 0);
    
    int q;
    cin >> q;
    long long totalAns = 0;
    
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) { // Query path sum U to V
            int u, v;
            cin >> u >> v;
            int lca = getLCA(u, v);
            long long ans = getRealTimeDist(u) + getRealTimeDist(v) - 2 * getRealTimeDist(lca);
            totalAns += ans;
        } else { // Update edge U-V to weight W
            int u, v; long long w;
            cin >> u >> v >> w;
            // Jo node deep hai, uske poore subtree mein weight update hoga
            int child = (depth[u] > depth[v]) ? u : v;
            long long diff = w - parentEdge[child];
            parentEdge[child] = w;
            rangeUpdate(tin[child], tout[child], diff);
        }
    }
    cout << totalAns << "\n";
    return 0;
}


