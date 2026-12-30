//! Navigating through token slices while tracking positions.

use super::types::{Token, TokenKind};

/// Reads tokens from a slice while tracking its position.
#[derive(Clone, Debug)]
pub struct Cursor<'source> {
    tokens: &'source [Token<'source>],
    current: usize,
}

impl<'source> Cursor<'source> {
    /// Creates a cursor for the given token sequence.
    pub fn new(tokens: &'source [Token<'source>]) -> Self {
        Self { tokens, current: 0 }
    }

    /// Gets the index of the next token to read.
    pub const fn current(&self) -> usize {
        self.current
    }

    /// Consumes and returns the next token.
    pub fn advance(&mut self) -> Option<&'source Token<'source>> {
        let token = self.peek()?;
        self.current += 1;

        Some(token)
    }

    /// Consumes the next token if it matches one of the given token kinds.
    pub fn advance_if(&mut self, candidates: &[TokenKind]) -> Option<&'source Token<'source>> {
        let token = self.peek()?;

        if !candidates.contains(&token.kind()) {
            return None;
        }

        self.current += 1;
        Some(token)
    }

    /// Checks whether the next token has the given kind without consuming it.
    pub fn check(&self, candidate: TokenKind) -> bool {
        self.peek().is_some_and(|token| token.kind() == candidate)
    }

    /// Gets the next token without consuming it.
    pub fn peek(&self) -> Option<&'source Token<'source>> {
        self.tokens.get(self.current)
    }

    /// Gets the token after the next one without consuming it.
    pub fn peek_next(&self) -> Option<&'source Token<'source>> {
        self.tokens.get(self.current + 1)
    }

    /// Gets the last consumed token without moving the cursor.
    pub fn peek_previous(&self) -> Option<&'source Token<'source>> {
        self.tokens.get(self.current.checked_sub(1)?)
    }

    /// Resets the next-token index to zero.
    pub fn reset(&mut self) {
        self.current = 0;
    }
}
