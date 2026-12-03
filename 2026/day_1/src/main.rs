use std::fs;
use std::collections::HashMap;
static INPUT_DATA: &str = "input";

fn main() {
    println!("Day 1: multiply together the three IDs which appear most often");

    let mut nums: HashMap<u32, u32> = HashMap::new();
    let mut most_result: u64 = 1;
    let mut least_result: u64 = 1;

    // Get totals
    for line in fs::read_to_string(INPUT_DATA).unwrap().lines() {
        let line_num = line.parse().unwrap();
        nums.entry(line_num).and_modify(
            |counter| *counter += 1).or_insert(1);
    }

    let (most, least) = sort(&nums);
    for (k, v) in most.clone().into_iter() {
        println!("Item: {} = {}", k, v);
        most_result = most_result * k as u64;

    }

    for (k, v) in least.clone().into_iter() {
        println!("Item: {} = {}", k, v);
        least_result = least_result * k as u64;
    }

    println!("IDs with most common appereances: {:?}", most);
    println!("IDs with least common appereances: {:?}", least);
    println!("Result for most common: {}", most_result);
    println!("Result for least common: {}", least_result);


}


// Sort the HashMap by value, returns a HashMap with the biggest 3 items
fn sort(nums: &HashMap<u32, u32>) -> (HashMap<u32, u32>, HashMap<u32, u32>) {
    let mut keys: Vec<u32> = nums.keys().copied().collect();
    let mut vals: Vec<u32> = nums.values().copied().collect();
    let mut most: HashMap<u32, u32> = HashMap::new();
    let mut least: HashMap<u32, u32> = HashMap::new();
    let n = keys.len();

    for i in 0..n {
        let mut swapped = false;
        for j in 0..n - 1 - i {
            if vals[j] < vals[j + 1] {
                vals.swap(j, j + 1);
                keys.swap(j, j + 1);
                swapped = true;
            }

        }

        if !swapped {
            break;
        }
    }

    most.insert(keys[0], vals[0]);
    most.insert(keys[1], vals[1]);
    most.insert(keys[2], vals[2]);


    least.insert(keys[n - 1], vals[n - 1]);
    least.insert(keys[n - 2], vals[n - 2]);
    least.insert(keys[n - 3], vals[n - 3]);

    (most, least)

}
