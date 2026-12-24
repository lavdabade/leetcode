class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        if(image[sr][sc] == color) return image;
        int n = image.size();
        int m = image[0].size();
        int origColor = image[sr][sc];
        int dr[] = {0, 1, 0, -1};
        int dc[] = {1, 0, -1, 0};
        queue<pair<int, int>> q;
        q.push({sr, sc});
        image[sr][sc] = color;
        while(!q.empty()) {
            int cr = q.front().first;
            int cc = q.front().second;
            q.pop();
            for(int i=0; i<4; i++) {
                int nr = cr + dr[i];
                int nc = cc + dc[i];
                if(nr>=0 && nr<n && nc>=0 && nc<m && image[nr][nc] == origColor) {
                    image[nr][nc] = color;
                    q.push({nr, nc});
                }
            }
        }
        return image;
    }
};