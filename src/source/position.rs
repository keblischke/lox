//! Updating source positions as text is consumed.

use std::fmt;

/// Tracks a zero-based byte offset and a one-based line and column.
#[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
pub struct Position {
    index: usize,
    line: usize,
    column: usize,
}

impl Position {
    /// Gets the byte offset.
    pub const fn index(&self) -> usize {
        self.index
    }

    /// Gets the line number.
    pub const fn line(&self) -> usize {
        self.line
    }

    /// Gets the column number.
    pub const fn column(&self) -> usize {
        self.column
    }

    /// Advances the byte offset and moves to the next column.
    pub(super) fn advance_column(&mut self, bytes: usize) {
        self.index += bytes;
        self.column += 1;
    }

    /// Advances the byte offset, moves to the next line and resets the column to one.
    pub(super) fn advance_line(&mut self, bytes: usize) {
        self.index += bytes;
        self.line += 1;
        self.column = 1;
    }
}

impl Default for Position {
    fn default() -> Self {
        Self {
            index: 0,
            line: 1,
            column: 1,
        }
    }
}

impl fmt::Display for Position {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "{}:{}", self.line, self.column)
    }
}
