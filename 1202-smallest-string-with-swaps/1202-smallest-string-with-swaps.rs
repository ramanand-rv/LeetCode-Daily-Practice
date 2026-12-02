struct DSU {
    parent: Vec<usize>,
    rank: Vec<usize>,
}

impl DSU {
    fn new(n: usize) -> Self {
        DSU {
            parent: (0..n).collect(),
            rank: vec![0; n],
        }
    }

    fn find(&mut self, x: usize) -> usize {
        // Path compression
        if self.parent[x] != x {
            self.parent[x] = self.find(self.parent[x]);
        }
        self.parent[x]
    }

    fn unite(&mut self, x: usize, y: usize) {
        let root_x = self.find(x);
        let root_y = self.find(y);
        if root_x == root_y {
            return;
        }
        // Union by rank
        if self.rank[root_x] < self.rank[root_y] {
            self.parent[root_x] = root_y;
        } else if self.rank[root_x] > self.rank[root_y] {
            self.parent[root_y] = root_x;
        } else {
            self.parent[root_y] = root_x;
            self.rank[root_x] += 1;
        }
    }
}

impl Solution {
    pub fn smallest_string_with_swaps(s: String, pairs: Vec<Vec<i32>>) -> String {
        let n = s.len();
        let mut dsu = DSU::new(n);

        // Connect indices
        for pair in pairs {
            dsu.unite(pair[0] as usize, pair[1] as usize);
        }

        let mut root = vec![0; n];
        let mut groups: Vec<Vec<char>> = vec![vec![]; n];

        // Group characters by their root
        let chars: Vec<char> = s.chars().collect();
        for i in 0..n {
            root[i] = dsu.find(i);
            groups[root[i]].push(chars[i]);
        }

        // Sort each group in descending order
        for group in groups.iter_mut() {
            group.sort_unstable_by(|a, b| b.cmp(a));
        }

        // Reconstruct the string
        let mut res = vec![' '; n];
        for i in 0..n {
            let r = root[i];
            res[i] = groups[r].pop().unwrap(); // Pop the smallest character
        }

        res.into_iter().collect()
    }
}