use crate::structures::set::Set;
use crate::interface::input::*;

fn pairs(word: &str) -> impl Iterator<Item = &str> {
    word.as_bytes().windows(2).map(|p| std::str::from_utf8(p).unwrap())
}

pub fn genome(mut input: Tokens<'_>) -> Result<usize> {
    let first = token(&mut input)?;
    let second = token(&mut input)?;
    end(&mut input)?;
    for s in [first, second] {
        if s.len() > 100_000 || !s.bytes().all(|b| b.is_ascii_uppercase()) {
            return Err("нужны геномы A–Z длиной до 100000".into());
        }
    }
    let mut index = Set::new();
    for pair in pairs(second) {
        index.add(pair);
    }
    Ok(pairs(first).filter(|pair| index.has(pair)).count())
}
