use super::table::{Method, Table};
pub struct Set {
    keys: Table<()>,
}

impl Set {
    pub fn new() -> Self { Self { keys: Table::new(10, Method::Double) } }
    pub fn add(&mut self, key: &str) { self.keys.insert(key, ()); }
    pub fn delete(&mut self, key: &str) { self.keys.remove(key); }
    pub fn has(&mut self, key: &str) -> bool { self.keys.get(key).is_some() }
    pub fn keys(&self) -> impl Iterator<Item = &str> { self.keys.keys() }
}
