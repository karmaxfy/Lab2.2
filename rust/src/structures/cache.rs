use super::Array;
use crate::structures::table::{Method, Table};

struct Node {
    key: String,
    value: i32,
    previous: Option<usize>,
    next: Option<usize>,
}
pub struct Cache {
    limit: usize,
    index: Table<usize>,
    nodes: Array<Node>,
    oldest: Option<usize>,
    newest: Option<usize>,
}

impl Cache {
    pub fn new(limit: usize) -> Self {
        Self {
            limit,
            index: Table::new(10, Method::Double),
            nodes: Array::default(),
            oldest: None,
            newest: None,
        }
    }

    fn detach(&mut self, id: usize) {
        let Node { previous, next, .. } = self.nodes[id];
        if let Some(p) = previous {
            self.nodes[p].next = next;
        } else {
            self.oldest = next;
        }
        if let Some(n) = next {
            self.nodes[n].previous = previous;
        } else {
            self.newest = previous;
        }
    }

    fn append(&mut self, id: usize) {
        self.nodes[id].previous = self.newest;
        self.nodes[id].next = None;
        if let Some(last) = self.newest {
            self.nodes[last].next = Some(id);
        } else {
            self.oldest = Some(id);
        }
        self.newest = Some(id);
    }

    fn touch(&mut self, key: &str) -> Option<usize> {
        let id = *self.index.get(key)?;
        self.detach(id);
        self.append(id);
        Some(id)
    }

    pub fn get(&mut self, key: &str) -> Option<i32> {
        let id = self.touch(key)?;
        Some(self.nodes[id].value)
    }

    pub fn set(&mut self, key: &str, value: i32) {
        if self.limit == 0 { return; }
        if let Some(id) = self.touch(key) {
            self.nodes[id].value = value;
            return;
        }
        let node = Node { key: key.to_owned(), value, previous: None, next: None };
        let id = if self.nodes.len() == self.limit {
            let id = self.oldest.expect("заполненный кэш имеет голову");
            self.detach(id);
            self.index.remove(&self.nodes[id].key);
            self.nodes[id] = node;
            id
        } else {
            let id = self.nodes.len();
            self.nodes.push(node);
            id
        };
        self.append(id);
        self.index.insert(key, id);
    }
}
