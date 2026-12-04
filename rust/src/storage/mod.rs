use crate::structures::set::Set;
use crate::interface::input::{end, token, tokens, Result};
use std::fs::{self, File};
use std::io::{self, Write};

fn save(path: &str, set: &Set) -> io::Result<()> {
    let temp = format!("{path}.tmp");
    let mut file = File::create(&temp)?;
    let result = set.keys().try_for_each(|key| writeln!(file, "{key}"))
        .and_then(|()| file.flush());
    drop(file);
    let result = result.and_then(|()| fs::rename(&temp, path));
    if result.is_err() { let _ = fs::remove_file(&temp); }
    result
}

pub fn query(path: &str, query: &str) -> Result<String> {
    let mut input = tokens(query);
    let op = token(&mut input)?;
    let key = token(&mut input)?;
    end(&mut input)?;
    if !matches!(op, "SET_AT" | "SETADD" | "SETDEL") {
        return Err("ожидается SETADD, SETDEL или SET_AT".into());
    }
    let text = match fs::read_to_string(path) {
        Ok(text) => text,
        Err(e) if e.kind() == io::ErrorKind::NotFound => String::new(),
        Err(e) => return Err(e.to_string()),
    };
    let mut set = Set::new();
    for raw in text.split_terminator('\n') {
        let line = raw.strip_suffix('\r').unwrap_or(raw);
        if line.is_empty() || line.bytes().any(|b| b.is_ascii_whitespace() || b == 11) {
            return Err("в файле должен быть один ключ в строке".into());
        }
        set.add(line);
    }
    if op == "SET_AT" {
        return Ok(set.has(key).to_string());
    }
    if op == "SETADD" { set.add(key); }
    else { set.delete(key); }
    save(path, &set).map_err(|e| e.to_string())?;
    Ok("OK".into())
}
