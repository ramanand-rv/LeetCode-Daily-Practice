impl Solution {
    pub fn friend_requests(n: i32, restrictions: Vec<Vec<i32>>, requests: Vec<Vec<i32>>) -> Vec<bool> {
        let n = n as usize;
        let mut parent: Vec<usize> = (0..n).collect();
        
        fn find(parent: &mut Vec<usize>, mut i: usize) -> usize {
            while parent[i] != i {
                parent[i] = parent[parent[i]]; // path halving
                i = parent[i];
            }
            i
        }
        
        let mut result = Vec::with_capacity(requests.len());
        
        for req in requests {
            let u = find(&mut parent, req[0] as usize);
            let v = find(&mut parent, req[1] as usize);
            
            let mut ok = true;
            for res in &restrictions {
                let rx = find(&mut parent, res[0] as usize);
                let ry = find(&mut parent, res[1] as usize);
                if (rx == u && ry == v) || (rx == v && ry == u) {
                    ok = false;
                    break;
                }
            }
            
            if ok {
                parent[v] = u; // merge groups
            }
            result.push(ok);
        }
        
        result
    }
}