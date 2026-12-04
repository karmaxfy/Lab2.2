use crate::structures::Stack;
use crate::interface::input::*;

pub fn baseball(input: Tokens<'_>) -> Result<i32> {
    let mut scores = Stack::default();
    let mut sum = 0_i32;
    for op in input {
        if op == "C" {
            sum -= scores.pop().ok_or("для C нужен предыдущий счёт")?;
            continue;
        }
        let score = match op {
            "D" => scores.top().and_then(|n| n.checked_mul(2)).ok_or("нет счёта или переполнение")?,
            "+" => {
                let last = scores.pop().ok_or("для + нужны два счёта")?;
                let previous = scores.top().ok_or("для + нужны два счёта")?;
                scores.push(last);
                last.checked_add(previous).ok_or("переполнение")?
            }
            n => n.parse::<i32>().ok().filter(|v| *v > 0).ok_or("ожидается положительный счёт")?,
        };
        sum = sum.checked_add(score).ok_or("переполнение суммы")?;
        scores.push(score);
    }
    Ok(sum)
}
