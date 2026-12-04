struct Node<T> {
    value: T,
    next: Option<Box<Node<T>>>,
}

pub struct SinglyList<T> {
    head: Option<Box<Node<T>>>,
}

impl<T> Default for SinglyList<T> {
    fn default() -> Self { Self { head: None } }
}

impl<T> SinglyList<T> {
    pub fn push_front(&mut self, value: T) {
        let node = Box::new(Node { value, next: self.head.take() });
        self.head = Some(node);
    }

    pub fn pop_front(&mut self) -> Option<T> {
        let mut first = self.head.take()?;
        self.head = first.next.take();
        Some(first.value)
    }

    pub fn front(&self) -> Option<&T> {
        self.head.as_ref().map(|node| &node.value)
    }
}
impl<T> Drop for SinglyList<T> {
    fn drop(&mut self) {
        while self.pop_front().is_some() {}
    }
}
