impl Solution {
    pub fn sort_items(n: i32, m: i32, mut group: Vec<i32>, before_items: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let m = m as usize;
        
        // 1. Assign unique group IDs to items without a group
        for i in 0..n {
            if group[i] == -1 {
                group[i] = (m + i) as i32;
            }
        }
        
        // 2. Build group dependencies
        let mut before_groups: Vec<Vec<i32>> = vec![vec![]; m + n];
        for i in 0..n {
            for &j in &before_items[i] {
                let j = j as usize;
                if group[j] != group[i] {
                    before_groups[group[i] as usize].push(group[j]);
                }
            }
        }
        
        // 3. Topological sort helper
        let toposort = |before: &Vec<Vec<i32>>| -> Vec<i32> {
            let size = before.len();
            let mut after: Vec<Vec<i32>> = vec![vec![]; size];
            let mut need = vec![0; size];
            let mut ready: Vec<i32> = Vec::new();
            
            for v in 0..size {
                need[v] = before[v].len();
                for &u in &before[v] {
                    after[u as usize].push(v as i32);
                }
                if need[v] == 0 {
                    ready.push(v as i32);
                }
            }
            
            let mut i = 0;
            // Dynamically growing queue
            while i < ready.len() {
                let u = ready[i] as usize;
                for &v in &after[u] {
                    let v_idx = v as usize;
                    need[v_idx] -= 1;
                    if need[v_idx] == 0 {
                        ready.push(v);
                    }
                }
                i += 1;
            }
            
            if ready.len() == size {
                ready
            } else {
                vec![]
            }
        };
        
        // 4. Sort items and groups
        let items = toposort(&before_items);
        let groups = toposort(&before_groups);
        
        if items.is_empty() || groups.is_empty() {
            return vec![];
        }
        
        // 5. Rank groups based on topological order
        let mut rank = vec![0; m + n];
        for (r, &g) in groups.iter().enumerate() {
            rank[g as usize] = r;
        }
        
        // 6. Stable sort items by group rank (Rust's sort_by_key is stable)
        let mut items = items;
        items.sort_by_key(|&x| rank[group[x as usize] as usize]);
        
        items
    }
}