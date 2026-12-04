use crate::structures::Array;
use crate::interface::input::*;

fn normalize(word: &str) -> Option<(String, usize)> {
    let mut lower = String::new();
    let mut accents = 0;
    for letter in word.chars() {
        if !letter.is_alphabetic() { return None; }
        accents += usize::from(letter.is_uppercase());
        lower.extend(letter.to_lowercase());
    }
    Some((lower, accents))
}

pub fn stress(mut input: Tokens<'_>) -> Result<usize> {
    let count = unsigned::<usize>(&mut input)?;
    let mut forms = Array::default();
    let mut lowercase = Array::default();
    for _ in 0..count {
        let word = token(&mut input)?;
        let (lower, accents) = normalize(word).ok_or("словарь должен содержать слова")?;
        if accents != 1 { return Err("в словарной форме нужна одна заглавная буква".into()); }
        forms.push(word.to_owned());
        lowercase.push(lower);
    }
    forms.sort();
    lowercase.sort();
    let errors = input.filter(|word| {
        let Some((lower, accents)) = normalize(word) else { return true };
        accents != 1 || (lowercase.has(&lower) && !forms.has(word))
    }).count();
    Ok(errors)
}
