use super::list::SinglyList;
#[derive(Default)]
pub struct Stack {
    list: SinglyList<i32>,
}

impl Stack {
    pub fn push(&mut self, value: i32) { self.list.push_front(value); }
    pub fn pop(&mut self) -> Option<i32> { self.list.pop_front() }
    pub fn top(&self) -> Option<i32> { self.list.front().copied() }
}
