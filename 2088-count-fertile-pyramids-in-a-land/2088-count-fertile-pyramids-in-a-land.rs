impl Solution {
    pub fn count_pyramids(grid: Vec<Vec<i32>>) -> i32 {
        fn count_up_down(grid: &Vec<Vec<i32>>, is_inv: bool) -> i32 {
            let rows = grid.len();
            let cols = grid[0].len();

            let mut cur = vec![0; cols];
            let mut pre = vec![0; cols];
            let mut res = 0;

            let (start, end, step): (isize, isize, isize) = if is_inv {
                (0, rows as isize, 1)
            } else {
                (rows as isize - 1, -1, -1)
            };

            let mut r = start;
            while r != end {
                let row = r as usize;
                for c in 0..cols {
                    if grid[row][c] == 0 {
                        cur[c] = 0;
                    } else if c == 0 || c == cols - 1 {
                        cur[c] = 1; // Edge
                    } else {
                        cur[c] = pre[c - 1].min(pre[c]).min(pre[c + 1]) + 1;
                    }
                    if cur[c] > 1 {
                        res += cur[c] - 1;
                    }
                }
                std::mem::swap(&mut cur, &mut pre);
                r += step;
            }
            res
        }

        count_up_down(&grid, false) + count_up_down(&grid, true)
    }
}