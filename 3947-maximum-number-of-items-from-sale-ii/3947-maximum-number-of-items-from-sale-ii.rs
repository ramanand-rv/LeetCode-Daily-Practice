impl Solution {
    pub fn maximum_sale_items(items: Vec<Vec<i32>>, budget: i32) -> i32 {
        let n = items.len();
        let mut cnt = vec![0; n + 1];
        
        // Count how many items have each factor
        for it in &items {
            cnt[it[0] as usize] += 1;
        }
        
        let mut mult = vec![0; n + 1];
        // For each factor f, count all items whose factor is a multiple of f
        for f in 1..=n {
            let mut m = f;
            while m <= n {
                mult[f] += cnt[m];
                m += f;
            }
        }
        
        let mut min_p = i32::MAX;
        let mut cand: Vec<(i32, i32)> = Vec::new();
        
        for it in &items {
            let f = it[0] as usize;
            let p = it[1];
            min_p = min_p.min(p);
            let g = mult[f] - 1;
            if g > 0 {
                cand.push((p, g));
            }
        }
        
        // Sort candidates by price ascending
        cand.sort_unstable_by_key(|&(p, _)| p);
        
        let mut spent = 0i64;
        let mut total = 0i64;
        let budget = budget as i64;
        
        for (p, g) in cand {
            if p > 2 * min_p {
                break;
            }
            
            // Buy as many as possible within budget, up to the limit g
            let can = (g as i64).min((budget - spent) / p as i64);
            total += can * 2;
            spent += can * p as i64;
        }
        
        // Spend remaining budget on the cheapest item
        total += (budget - spent) / min_p as i64;
        
        total as i32
    }
}