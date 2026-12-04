use crate::algorithms::{baseball::baseball, genome::genome, stress::stress, tree::tree, hash::{hash_demo, benchmark}, lru::lru};
use crate::{interface::input::*, storage};
use std::io::{self, Write};

fn ask(prompt: &str) -> Result<String> {
    print!("{prompt}");
    io::stdout().flush().map_err(|e| e.to_string())?;
    let mut line = String::new();
    if io::stdin().read_line(&mut line).map_err(|e| e.to_string())? == 0 {
        return Err("BACK".into());
    }
    let line = line.trim_end_matches(['\r', '\n']).to_owned();
    if line == "BACK" || line == "exit" { return Err("BACK".into()); }
    Ok(line)
}

fn run(choice: &str) -> Result<()> {
    match choice {
        "1" => println!("{}", baseball(tokens(&ask("Операции: ")?))?),
        "2" => {
            let path = ask("Файл: ")?;
            loop { println!("{}", storage::query(&path, &ask("Запрос (BACK - меню): ")?)?); }
        }
        "3" => {
            let first = ask("Первый геном: ")?;
            let second = ask("Второй геном: ")?;
            println!("{}", genome(tokens(&format!("{first} {second}")))?);
        }
        "4" => {
            let mut text = ask("Количество слов: ")?;
            let mut header = tokens(&text);
            let n = unsigned::<usize>(&mut header)?;
            end(&mut header)?;
            for _ in 0..n { text.push_str(&format!("\n{}", ask("Слово: ")?)); }
            text.push_str(&format!("\n{}", ask("Текст: ")?));
            println!("{}", stress(tokens(&text))?);
        }
        "5" => println!("{}", tree(tokens(&ask("Ключи дерева: ")?))?),
        "6" | "6.1" | "6.2" => {
            let method = ask("Метод (linear / double / bench): ")?;
            if method == "bench" { benchmark(); return Ok(()); }
            let mut text = String::new();
            loop {
                let line = ask("Команда (END - выполнить): ")?;
                if line == "END" { break; }
                text.push_str(&line);
                text.push('\n');
            }
            hash_demo(&method, tokens(&text))?;
        }
        "7" => {
            let mut text = ask("Ёмкость и число запросов: ")?;
            let mut header = tokens(&text);
            unsigned::<usize>(&mut header)?;
            let n = unsigned::<usize>(&mut header)?;
            end(&mut header)?;
            for _ in 0..n { text.push_str(&format!("\n{}", ask("Запрос: ")?)); }
            println!("{}", lru(tokens(&text))?);
        }
        _ => println!("Нет такого задания"),
    }
    Ok(())
}

pub fn run_menu() -> Result<()> {
    loop {
        println!("\n1. Бейсбол\n2. Множество\n3. Геном\n4. Ударения\n5. Чтение змейкой\n6.1. Хеширование\n6.2. Реструктуризация\n7. LRU-кэш\n0. Выход");
        let choice = match ask("Выбор: ") { Ok(line) => line, Err(_) => return Ok(()) };
        if choice == "0" { return Ok(()); }
        if let Err(error) = run(&choice) {
            if error != "BACK" { println!("Ошибка: {error}"); }
        }
    }
}
