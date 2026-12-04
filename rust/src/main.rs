mod algorithms;
mod structures;
mod interface;
mod storage;

use algorithms::{baseball::baseball, genome::genome, stress::stress, tree::tree, hash::{hash_demo, benchmark}, lru::lru};
use interface::{input::*, menu};
use std::io::{self, IsTerminal, Read};

fn baseball_interactive() -> Result<()> {
    loop {
        let mut line = String::new();
        if io::stdin().read_line(&mut line).map_err(|e| e.to_string())? == 0 { break; }
        let line = line.trim_end_matches(['\r', '\n']);
        if line == "exit" { break; }
        match baseball(tokens(line)) {
            Ok(score) => println!("{score}"),
            Err(error) => eprintln!("Ошибка: {error}"),
        }
    }
    Ok(())
}

fn run() -> Result<()> {
    let mut args = structures::Array::default();
    for arg in std::env::args().skip(1) {
        args.push(arg);
    }
    let Some(mode) = args.first().map(String::as_str) else {
        return menu::run_menu();
    };
    match (mode, args.len()) {
        ("--help", 1) => {
            println!("ЛР2, вариант 29\nbaseball genome stress tree hash linear|double bench lru\n--file путь --query 'SETADD ключ' (SETDEL, SET_AT)");
            return Ok(());
        }
        ("--file", 4) if args[2] == "--query" => {
            println!("{}", storage::query(&args[1], &args[3])?);
            return Ok(());
        }
        ("bench", 1) => {
            benchmark();
            return Ok(());
        }
        ("baseball", 1) if io::stdin().is_terminal() => return baseball_interactive(),
        ("baseball" | "genome" | "stress" | "tree" | "lru", 1) | ("hash", 2) => {},
        _ => return Err("неизвестная команда или число аргументов".into()),
    }
    let mut text = String::new();
    io::stdin().read_to_string(&mut text).map_err(|e| e.to_string())?;
    let input = tokens(&text);
    match mode {
        "baseball" => println!("{}", baseball(input)?),
        "genome" => println!("{}", genome(input)?),
        "stress" => println!("{}", stress(input)?),
        "tree" => println!("{}", tree(input)?),
        "lru" => println!("{}", lru(input)?),
        "hash" => hash_demo(&args[1], input)?,
        _ => unreachable!(),
    }
    Ok(())
}

fn main() {
    if let Err(error) = run() {
        eprintln!("Ошибка: {error}");
        std::process::exit(1);
    }
}
