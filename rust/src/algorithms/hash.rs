use crate::structures::Array;
use crate::structures::table::{Method, Table};
use crate::interface::input::*;

pub fn hash_demo(method: &str, mut input: Tokens<'_>) -> Result<()> {
    let method = match method {
        "linear" => Method::Linear,
        "double" => Method::Double,
        _ => return Err("выберите linear или double".into()),
    };
    let mut table = Table::<String>::new(10, method);
    while let Some(op) = input.next() {
        match op {
            "SIZE" => println!("{}", table.len),
            "CAP" => println!("{}", table.capacity()),
            "PUT" => table.insert(token(&mut input)?, token(&mut input)?.into()),
            "ADD" => {
                let key = token(&mut input)?;
                if table.get(key).is_none() {
                    table.insert(key, key.into());
                }
            }
            "DEL" => table.remove(token(&mut input)?),
            "GET" => println!("{}", table.get(token(&mut input)?).map_or("-1", String::as_str)),
            "HAS" => println!("{}", table.get(token(&mut input)?).is_some()),
            _ => return Err("неизвестная команда таблицы".into()),
        }
    }
    Ok(())
}

pub fn benchmark() {
    let mut random = 29_u32;
    let mut keys = Array::default();
    for i in 0..8500 {
        random = random.wrapping_mul(1664525).wrapping_add(1013904223);
        keys.push(format!("{random}-{i}"));
    }
    println!("method load insert hit miss");
    for (name, method) in [("linear", Method::Linear), ("double", Method::Double)] {
        for count in [5000,7500,8500] {
            let mut table = Table::new(10000, method);
            for key in keys.iter().take(count) { table.insert(key, ()); }
            let insert = table.probes as f64 / count as f64;
            table.probes = 0;
            for key in keys.iter().take(count) { table.get(key); }
            let hit = table.probes as f64 / count as f64;
            table.probes = 0;
            for key in keys.iter().take(count) { table.get(&format!("?{key}")); }
            let miss = table.probes as f64 / count as f64;
            println!("{name} {}% {insert:.3} {hit:.3} {miss:.3}",count / 100);
        }
    }
}
