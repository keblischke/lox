//! Reporting errors with source positions.

use crate::source::Position;

/// Report an error and its position to standard error.
pub fn report(message: &str, position: Position) {
    eprintln!("Error at {position} -> {message}");
}
