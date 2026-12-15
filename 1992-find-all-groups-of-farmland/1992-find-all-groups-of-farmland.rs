impl Solution {
    pub fn find_farmland(mut land: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let m = land.len() as isize;
        let n = land[0].len() as isize;
        let mut result = Vec::new();

        fn dfs(land: &mut Vec<Vec<i32>>, r: isize, c: isize,
               m: isize, n: isize, bounds: &mut [i32; 4]) {
            if r < 0 || r >= m || c < 0 || c >= n || land[r as usize][c as usize] != 1 {
                return;
            }

            // Mark visited
            land[r as usize][c as usize] = 0;

            bounds[0] = bounds[0].min(r as i32);
            bounds[1] = bounds[1].min(c as i32);
            bounds[2] = bounds[2].max(r as i32);
            bounds[3] = bounds[3].max(c as i32);

            dfs(land, r + 1, c, m, n, bounds);
            dfs(land, r - 1, c, m, n, bounds);
            dfs(land, r, c + 1, m, n, bounds);
            dfs(land, r, c - 1, m, n, bounds);
        }

        for r in 0..m {
            for c in 0..n {
                if land[r as usize][c as usize] == 1 {
                    let mut bounds = [r as i32, c as i32, r as i32, c as i32];
                    dfs(&mut land, r, c, m, n, &mut bounds);
                    result.push(bounds.to_vec());
                }
            }
        }
        result
    }
}