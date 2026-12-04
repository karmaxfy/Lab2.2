use std::ops::{Index, IndexMut};

pub struct Array<T> {
    items: Box<[Option<T>]>,
    len: usize,
}

impl<T> Default for Array<T> {
    fn default() -> Self {
        Self { items: Box::default(), len: 0 }
    }
}

impl<T> Array<T> {
    fn grow(&mut self) {
        let capacity = if self.items.is_empty() { 4 } else {
            self.items.len().checked_mul(2).expect("массив слишком велик")
        };
        let mut buffer = Box::<[Option<T>]>::new_uninit_slice(capacity);
        for slot in buffer.iter_mut() { slot.write(None); }
        let mut buffer = unsafe { buffer.assume_init() };
        for i in 0..self.len {
            buffer[i] = self.items[i].take();
        }
        self.items = buffer;
    }

    pub fn len(&self) -> usize { self.len }

    pub fn push(&mut self, value: T) {
        if self.len == self.items.len() { self.grow(); }
        self.items[self.len] = Some(value);
        self.len += 1;
    }

    pub fn first(&self) -> Option<&T> {
        if self.len == 0 { None } else { self.items[0].as_ref() }
    }

    pub fn iter(&self) -> impl Iterator<Item = &T> {
        self.items[..self.len].iter().map(|slot| slot.as_ref().unwrap())
    }

    pub fn reverse_from(&mut self, start: usize) {
        for i in 0..(self.len - start) / 2 {
            self.items.swap(start + i, self.len - 1 - i);
        }
    }
}

impl<T> Index<usize> for Array<T> {
    type Output = T;
    fn index(&self, index: usize) -> &T {
        assert!(index < self.len);
        self.items[index].as_ref().unwrap()
    }
}

impl<T> IndexMut<usize> for Array<T> {
    fn index_mut(&mut self, index: usize) -> &mut T {
        assert!(index < self.len);
        self.items[index].as_mut().unwrap()
    }
}

impl Array<String> {
    fn sift(&mut self, mut root: usize, count: usize) {
        while root < count / 2 {
            let mut child = root * 2 + 1;
            if child + 1 < count && self[child] < self[child + 1] { child += 1; }
            if self[root] >= self[child] { break; }
            self.items.swap(root, child);
            root = child;
        }
    }
    pub fn sort(&mut self) {
        for i in (0..self.len / 2).rev() { self.sift(i, self.len); }
        for i in (1..self.len).rev() {
            self.items.swap(0, i);
            self.sift(0, i);
        }
    }
    pub fn has(&self, value: &str) -> bool {
        let mut left = 0;
        let mut right = self.len;
        while left < right {
            let mid = left + (right - left) / 2;
            let word = self[mid].as_str();
            if word == value { return true; }
            if word < value { left = mid + 1; }
            else { right = mid; }
        }
        false
    }
}
