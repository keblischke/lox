//! REPL and file input for the Lox interpreter.

use std::fs;
use std::io::{self, Write};

use crate::error::LoxError;
use crate::error_reporter::ErrorReporter;

/// Processes Lox source code from an interactive prompt or a script file.
#[derive(Debug, Default)]
pub struct Interpreter {
    /// Tracks errors reported during the current run.
    error_reporter: ErrorReporter,
}

impl Interpreter {
    /// Creates a new Lox interpreter.
    ///
    /// # Returns
    ///
    /// A new [`Interpreter`] with no errors recorded.
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::interpreter::Interpreter;
    /// let interpreter = Interpreter::new();
    /// ```
    pub fn new() -> Self {
        Self::default()
    }

    /// Scans, parses, and executes the provided Lox source code.
    ///
    /// # Arguments
    ///
    /// * `source` - The Lox source code for this run.
    fn run(&mut self, source: &str) {
        self.error_reporter.reset();

        println!("{source}");
    }

    /// Reads and processes one line at a time from standard input.
    ///
    /// # Returns
    ///
    /// `Ok(())` when standard input reaches the end of the stream.
    ///
    /// # Errors
    ///
    /// Returns [`LoxError::Io`] if flushing the prompt or reading a line fails.
    ///
    /// # Examples
    ///
    /// ```no_run
    /// # use lox::interpreter::Interpreter;
    /// let mut interpreter = Interpreter::new();
    /// interpreter.run_prompt()?;
    /// # Ok::<(), lox::LoxError>(())
    /// ```
    pub fn run_prompt(&mut self) -> Result<(), LoxError> {
        let mut input = String::new();

        loop {
            print!("> ");
            io::stdout().flush()?;

            if io::stdin().read_line(&mut input)? == 0 {
                break;
            }

            self.run(input.trim_end());
            input.clear();
        }

        Ok(())
    }

    /// Reads and processes an entire Lox script in a single run.
    ///
    /// # Arguments
    ///
    /// * `file_path` - The path to the Lox script file.
    ///
    /// # Returns
    ///
    /// `Ok(())` after processing the script.
    ///
    /// # Errors
    ///
    /// Returns [`LoxError::Input`] if the file cannot be opened or read as UTF-8.
    ///
    /// # Examples
    ///
    /// ```no_run
    /// # use lox::interpreter::Interpreter;
    /// let mut interpreter = Interpreter::new();
    /// interpreter.run_file("script.lox")?;
    /// # Ok::<(), lox::LoxError>(())
    /// ```
    pub fn run_file(&mut self, file_path: &str) -> Result<(), LoxError> {
        let source = fs::read_to_string(file_path).map_err(LoxError::Input)?;

        self.run(&source);

        Ok(())
    }
}
