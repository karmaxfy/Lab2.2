use super::Array;

#[derive(Clone, Copy)]
pub enum Method {
    Linear,
    Double,
}

enum Slot<T> {
    Empty,
    Deleted,
    Active(String, T),
}

pub struct Table<T> {
    slots: Array<Slot<T>>,
    pub len: usize,
    used: usize,
    pub probes: u64,
    method: Method,
}

fn gcd(mut a: usize, mut b: usize) -> usize {
    while b != 0 {
        (a, b) = (b, a % b);
    }
    a
}

impl<T> Table<T> {
    pub fn new(capacity: usize, method: Method) -> Self {
        assert!(capacity >= 2);
        let mut slots = Array::default();
        for _ in 0..capacity { slots.push(Slot::Empty); }
        Self {
            slots,
            len: 0,
            used: 0,
            probes: 0,
            method,
        }
    }

    pub fn capacity(&self) -> usize {
        self.slots.len()
    }
    fn locate(&mut self, key: &str) -> (usize, bool) {
        let mut hash = 14695981039346656037_u64;
        let mut second = 5381_u64;
        for byte in key.bytes() {
            hash = (hash ^ u64::from(byte)).wrapping_mul(1099511628211);
            if matches!(self.method, Method::Double) {
                second = second.wrapping_mul(33).wrapping_add(u64::from(byte));
            }
        }
        let capacity = self.capacity();
        let mut at = (hash % capacity as u64) as usize;
        let mut step = 1;
        if matches!(self.method, Method::Double) {
            step += (second % (capacity-1) as u64) as usize;
            while gcd(step, capacity) != 1 {
                step += 1;
            }
        }
        let mut first_deleted = None;
        for _ in 0..capacity {
            self.probes += 1;
            match &self.slots[at] {
                Slot::Empty => return (first_deleted.unwrap_or(at), false),
                Slot::Deleted => {
                    first_deleted.get_or_insert(at);
                }
                Slot::Active(existing, _) if existing == key => return (at, true),
                Slot::Active(_, _) => {}
            }
            at = (at + step) % capacity;
        }
        (first_deleted.expect("таблица должна иметь свободную ячейку"), false)
    }

    pub fn get(&mut self, key: &str) -> Option<&T> {
        let (index, exists) = self.locate(key);
        if exists {
            if let Slot::Active(_, value) = &self.slots[index] {
                return Some(value);
            }
        }
        None
    }

    pub fn insert(&mut self, key: &str, value: T) {
        let (index, _) = self.locate(key);
        if let Slot::Active(_, old) = &mut self.slots[index] {
            *old = value;
            return;
        }
        self.used += usize::from(matches!(self.slots[index], Slot::Empty));
        self.slots[index] = Slot::Active(key.to_owned(), value);
        self.len += 1;
        let capacity = self.capacity();
        if self.len >= capacity - capacity / 10 {
            self.rebuild(capacity * 2);
        } else if self.used >= capacity - capacity / 50 {
            self.rebuild(capacity);
        }
    }

    pub fn remove(&mut self, key: &str) {
        let (index, exists) = self.locate(key);
        if exists {
            self.slots[index] = Slot::Deleted;
            self.len -= 1;
        }
    }

    fn rebuild(&mut self, capacity: usize) {
        let mut next = Self::new(capacity, self.method);
        for i in 0..self.slots.len() {
            let slot = std::mem::replace(&mut self.slots[i], Slot::Empty);
            if let Slot::Active(key, value) = slot {
                let (index, _) = next.locate(&key);
                next.slots[index] = Slot::Active(key, value);
            }
        }
        next.len = self.len;
        next.used = self.len;
        next.probes += self.probes;
        *self = next;
    }

    pub fn keys(&self) -> impl Iterator<Item = &str> {
        self.slots.iter().filter_map(|s| match s {
            Slot::Active(key, _) => Some(key.as_str()),
            _ => None,
        })
    }
}
