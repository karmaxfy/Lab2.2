use std::cell::RefCell;
use std::rc::{Rc, Weak};

type Link<T> = Option<Rc<RefCell<Node<T>>>>;
struct Node<T> {
    value: T,
    next: Link<T>,
    prev: Weak<RefCell<Node<T>>>,
}

pub struct DoublyList<T> {
    head: Link<T>,
    tail: Link<T>,
    len: usize,
}

impl<T> Default for DoublyList<T> {
    fn default() -> Self { Self { head: None, tail: None, len: 0 } }
}

impl<T> DoublyList<T> {
    pub fn push_back(&mut self, value: T) {
        let node = Rc::new(RefCell::new(Node {
            value, next: None, prev: Weak::new(),
        }));
        if let Some(tail) = self.tail.take() {
            node.borrow_mut().prev = Rc::downgrade(&tail);
            tail.borrow_mut().next = Some(node.clone());
        } else {
            self.head = Some(node.clone());
        }
        self.tail = Some(node);
        self.len += 1;
    }
    pub fn pop_front(&mut self) -> Option<T> {
        let head = self.head.take()?;
        self.head = head.borrow_mut().next.take();
        if let Some(next) = &self.head {
            next.borrow_mut().prev = Weak::new();
        } else {
            self.tail = None;
        }
        self.len -= 1;
        Some(Rc::try_unwrap(head).ok().unwrap().into_inner().value)
    }
    pub fn len(&self) -> usize { self.len }
}

impl<T> Drop for DoublyList<T> {
    fn drop(&mut self) {
        while self.pop_front().is_some() {}
    }
}
