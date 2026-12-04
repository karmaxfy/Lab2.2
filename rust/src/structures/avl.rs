use super::Array;
use std::cmp::Ordering;
use super::queue::Queue;

type Branch = Option<Box<Node>>;
struct Node {
    key: i32,
    height: i32,
    left: Branch,
    right: Branch,
}

fn height(branch: &Branch) -> i32 {
    branch.as_ref().map_or(0, |node| node.height)
}
fn update(node: &mut Node) {
    node.height = 1 + height(&node.left).max(height(&node.right));
}
fn balance(node: &Node) -> i32 {
    height(&node.left) - height(&node.right)
}
fn rotate_left(mut node: Box<Node>) -> Box<Node> {
    let mut top = node.right.take().expect("правая ветвь при повороте");
    node.right = top.left.take();
    update(&mut node);
    top.left = Some(node);
    update(&mut top);
    top
}
fn rotate_right(mut node: Box<Node>) -> Box<Node> {
    let mut top = node.left.take().expect("левая ветвь при повороте");
    node.left = top.right.take();
    update(&mut node);
    top.right = Some(node);
    update(&mut top);
    top
}
fn insert(branch: Branch, key: i32) -> Box<Node> {
    let Some(mut node) = branch else {
        return Box::new(Node { key, height: 1, left: None, right: None });
    };
    match key.cmp(&node.key) {
        Ordering::Less => node.left = Some(insert(node.left.take(), key)),
        Ordering::Greater => node.right = Some(insert(node.right.take(), key)),
        Ordering::Equal => return node,
    }
    update(&mut node);
    if balance(&node) > 1 {
        if node.left.as_deref().is_some_and(|child| balance(child) < 0) {
            node.left = node.left.take().map(rotate_left);
        }
        return rotate_right(node);
    }
    if balance(&node) < -1 {
        if node.right.as_deref().is_some_and(|child| balance(child) > 0) {
            node.right = node.right.take().map(rotate_right);
        }
        return rotate_left(node);
    }
    node
}

#[derive(Default)]
pub struct Tree(Branch);

impl Tree {
    pub fn insert(&mut self, key: i32) {
        self.0 = Some(insert(self.0.take(), key));
    }

    pub fn zigzag(&self) -> Array<i32> {
        let Some(root) = self.0.as_deref() else { return Array::default() };
        let mut queue = Queue::default();
        queue.push(root);
        let mut keys = Array::default();
        let mut reverse = false;
        while !queue.is_empty() {
            let start = keys.len();
            for _ in 0..queue.len() {
                let node = queue.pop().unwrap();
                keys.push(node.key);
                if let Some(left) = node.left.as_deref() { queue.push(left); }
                if let Some(right) = node.right.as_deref() { queue.push(right); }
            }
            if reverse {
                keys.reverse_from(start);
            }
            reverse = !reverse;
        }
        keys
    }
}
