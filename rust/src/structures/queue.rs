use super::dlist::DoublyList;
pub struct Queue<T> {
    list: DoublyList<T>,
}

impl<T> Default for Queue<T> {
    fn default() -> Self { Self { list: DoublyList::default() } }
}

impl<T> Queue<T> {
    pub fn push(&mut self, value: T) { self.list.push_back(value); }
    pub fn pop(&mut self) -> Option<T> { self.list.pop_front() }
    pub fn len(&self) -> usize { self.list.len() }
    pub fn is_empty(&self) -> bool { self.len() == 0 }
}
