use crate::structures::cache::Cache;
use crate::interface::input::*;

pub fn lru(mut input: Tokens<'_>) -> Result<String> {
    let limit = unsigned(&mut input)?;
    let count = unsigned::<usize>(&mut input)?;
    let mut cache = Cache::new(limit);
    let mut answers = String::new();
    for _ in 0..count {
        let op = token(&mut input)?;
        let key = number::<i32>(&mut input)?.to_string();
        match op {
            "SET" => cache.set(&key, number(&mut input)?),
            "GET" => {
                if !answers.is_empty() { answers.push(' '); }
                answers.push_str(&cache.get(&key).unwrap_or(-1).to_string());
            }
            _ => return Err("ожидается SET или GET".into()),
        }
    }
    end(&mut input)?;
    Ok(answers)
}

