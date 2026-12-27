//! Navigating through source text while tracking positions.

use crate::source::Position;

/// Reads characters from a source text while tracking its position.
///
/// Navigation treats CR, LF and CRLF as a single LF. Lexemes retain the original bytes.
#[derive(Clone, Debug)]
pub struct Cursor<'source> {
    source: &'source str,
    start: Position,
    current: Position,
}

impl<'a> Cursor<'a> {
    /// Creates a cursor for the given source text.
    pub fn new(source: &'a str) -> Self {
        Self {
            source,
            start: Position::default(),
            current: Position::default(),
        }
    }

    /// Gets the start position of the current lexeme.
    pub const fn start(&self) -> Position {
        self.start
    }

    /// Gets the current position in the source.
    pub const fn current(&self) -> Position {
        self.current
    }

    /// Consumes and returns the next character, normalizing CR and CRLF to LF.
    pub fn advance(&mut self) -> Option<char> {
        let (character, bytes) = self.read_at(self.current.index())?;

        self.consume(character, bytes);

        Some(character)
    }

    /// Consumes the next character if it matches the given character.
    pub fn advance_if(&mut self, expected: char) -> bool {
        let Some((character, bytes)) = self.read_at(self.current.index()) else {
            return false;
        };

        if character != expected {
            return false;
        }

        self.consume(character, bytes);

        true
    }

    /// Gets the next character without consuming it.
    pub fn peek(&self) -> Option<char> {
        let (character, _) = self.read_at(self.current.index())?;

        Some(character)
    }

    /// Gets the character after the next one without consuming it.
    pub fn peek_next(&self) -> Option<char> {
        let index = self.current.index();
        let (_, bytes) = self.read_at(index)?;
        let (character, _) = self.read_at(index + bytes)?;

        Some(character)
    }

    /// Looks back without moving the cursor.
    pub fn peek_previous(&self) -> Option<char> {
        let previous = self
            .source
            .get(..self.current.index())?
            .chars()
            .next_back()?;

        Some(if previous == '\r' { '\n' } else { previous })
    }

    /// Marks the current position as the start of a lexeme.
    pub fn mark_start(&mut self) {
        self.start = self.current;
    }

    /// Gets the original bytes consumed since the last mark or reset.
    pub fn lexeme(&self) -> &'a str {
        &self.source[self.start.index()..self.current.index()]
    }

    /// Resets both positions to the start of the source.
    pub fn reset(&mut self) {
        self.start = Position::default();
        self.current = Position::default();
    }

    /// Updates the position after consuming a character.
    fn consume(&mut self, character: char, bytes: usize) {
        if character == '\n' {
            self.current.advance_line(bytes);
        } else {
            self.current.advance_column(bytes);
        }
    }

    /// Returns the normalized character and its byte length in the original source.
    fn read_at(&self, index: usize) -> Option<(char, usize)> {
        let mut chars = self.source.get(index..)?.chars();
        let character = chars.next()?;

        if character == '\r' {
            let bytes = if chars.next() == Some('\n') { 2 } else { 1 };
            return Some(('\n', bytes));
        }

        Some((character, character.len_utf8()))
    }
}
