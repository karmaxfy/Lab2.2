use crate::structures::Tree;
use crate::interface::input::*;

pub fn tree(input: Tokens<'_>) -> Result<String> {
    let mut tree = Tree::default();
    for key in input {
        tree.insert(key.parse().map_err(|_| "ожидается целочисленный ключ i32")?);
    }
    let keys = tree.zigzag();
    let mut answer = String::new();
    for key in keys.iter() {
        if !answer.is_empty() { answer.push(' '); }
        answer.push_str(&key.to_string());
    }
    Ok(answer)
}
