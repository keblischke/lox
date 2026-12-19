#![allow(unused)]

use std::env;
use std::process::ExitCode;

use lox::{Interpreter, LoxError, error};

fn main() -> ExitCode {
    let args: Vec<String> = env::args().skip(1).collect();
    let mut interpreter = Interpreter::new();

    let result = match args.as_slice() {
        [] => interpreter.run_prompt(),
        [file_path] => interpreter.run_file(file_path),
        _ => Err(LoxError::Usage("Usage: lox [script_file]".into())),
    };

    match result {
        Ok(()) => ExitCode::from(error::EXIT_SUCCESS),
        Err(err) => {
            eprintln!("{err}");

            let code = match err {
                LoxError::Usage(_) => error::EXIT_USAGE_ERROR,
                LoxError::Compilation(_) => error::EXIT_COMPILATION_ERROR,
                LoxError::Input(_) => error::EXIT_INPUT_ERROR,
                LoxError::Runtime(_) => error::EXIT_RUNTIME_ERROR,
                LoxError::Io(_) => error::EXIT_IO_ERROR,
            };

            ExitCode::from(code)
        }
    }
}
