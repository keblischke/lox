//! Error types and exit codes used by the Lox interpreter.

use std::{error, fmt, io};

/// An error that can occur while running the Lox interpreter.
#[derive(Debug)]
pub enum LoxError {
    /// Invalid command-line arguments were provided.
    Usage(String),

    /// An error occurred during lexical analysis or parsing.
    Compilation(String),

    /// The specified source file could not be opened or read.
    Input(io::Error),

    /// An error occurred while executing a Lox program.
    Runtime(String),

    /// An I/O operation failed.
    Io(io::Error),
}

impl fmt::Display for LoxError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::Usage(message) | Self::Compilation(message) | Self::Runtime(message) => {
                f.write_str(message)
            }
            Self::Input(err) | Self::Io(err) => write!(f, "{err}"),
        }
    }
}

impl error::Error for LoxError {
    fn source(&self) -> Option<&(dyn error::Error + 'static)> {
        match self {
            Self::Input(err) | Self::Io(err) => Some(err),
            _ => None,
        }
    }
}

impl From<io::Error> for LoxError {
    fn from(err: io::Error) -> Self {
        Self::Io(err)
    }
}

/// Exit code for successful execution.
pub const EXIT_SUCCESS: u8 = 0;

/// Exit code for invalid command-line arguments.
pub const EXIT_USAGE_ERROR: u8 = 64;

/// Exit code for lexical or syntax errors.
pub const EXIT_COMPILATION_ERROR: u8 = 65;

/// Exit code when the source file cannot be opened or read.
pub const EXIT_INPUT_ERROR: u8 = 66;

/// Exit code for errors during program execution.
pub const EXIT_RUNTIME_ERROR: u8 = 70;

/// Exit code for other I/O failures.
pub const EXIT_IO_ERROR: u8 = 74;
