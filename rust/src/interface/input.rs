pub type Tokens<'a> = std::iter::Filter<std::str::Split<'a, fn(char) -> bool>, fn(&&str) -> bool>;
fn separator(c: char) -> bool { matches!(c, ' ' | '\t' | '\r' | '\n' | '\u{000B}' | '\u{000C}') }
fn nonempty(s: &&str) -> bool { !s.is_empty() }
pub fn tokens(text: &str) -> Tokens<'_> {
    text.split(separator as fn(char) -> bool).filter(nonempty as fn(&&str) -> bool)
}

pub fn unsigned<T: std::str::FromStr>(input: &mut Tokens<'_>) -> Result<T> {
    let s = token(input)?;
    if !s.bytes().all(|b| b.is_ascii_digit()) { return Err("ожидается неотрицательное целое".into()); }
    s.parse().map_err(|_| "число вне диапазона".into())
}
pub type Result<T> = std::result::Result<T, String>;

pub fn token<'a>(input: &mut Tokens<'a>) -> Result<&'a str> {
    input.next().ok_or_else(|| "не хватает входных данных".into())
}

pub fn number<T: std::str::FromStr>(input: &mut Tokens<'_>) -> Result<T> {
    token(input)?.parse().map_err(|_| "неверное целое или число вне диапазона".into())
}

pub fn end(input: &mut Tokens<'_>) -> Result<()> {
    if input.next().is_some() { Err("лишние входные данные".into()) } else { Ok(()) }
}

