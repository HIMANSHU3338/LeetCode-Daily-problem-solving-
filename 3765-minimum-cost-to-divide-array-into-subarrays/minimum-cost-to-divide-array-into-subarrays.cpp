class Solution {
    struct Line {
        long long m, b;
        long long eval(long long x) const {
            return m * x + b;
        }
    };
    static bool redundant(const Line& a, const Line& b, const Line& c) {
        return (__int128)(b.b - a.b) * (b.m - c.m) >=
               (__int128)(c.b - b.b) * (a.m - b.m);
    }
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefixNums(n + 1), prefixCost(n + 1);

        for (int i = 1; i <= n; ++i) {
            prefixNums[i] = prefixNums[i - 1] + nums[i - 1];
            prefixCost[i] = prefixCost[i - 1] + cost[i - 1];
        }
        const long long INF = LLONG_MAX / 4;
        vector<long long> prev(n + 1, INF), cur(n + 1, INF);
        prev[0] = 0;
        long long answer = INF;
        for (int parts = 1; parts <= n; ++parts) {
            fill(cur.begin(), cur.end(), INF);
            deque<Line> hull;
            for (int r = parts; r <= n; ++r) {
                int x = r - 1;
                if (prev[x] != INF) {
                    Line line{-prefixCost[x], prev[x]};
                    while (hull.size() >= 2 &&
                           redundant(hull[hull.size() - 2], hull.back(), line)) {
                        hull.pop_back();
                    }
                    hull.push_back(line);
                }
                long long queryX = prefixNums[r] + 1LL * k * parts;
                while (hull.size() >= 2 &&
                       hull[0].eval(queryX) >= hull[1].eval(queryX)) {
                    hull.pop_front();
                }
                cur[r] = queryX * prefixCost[r] + hull.front().eval(queryX);
            }
            answer = min(answer, cur[n]);
            swap(prev, cur);
        }
        return answer;
    }
};