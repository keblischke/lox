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

#[cfg(test)]
mod tests {
    use super::*;
    use crate::{source::Position, token::Plus};

    #[test]
    fn peek_previous_at_start_and_after_reset() {
        let tokens = [Plus::new("+", Position::default()).into()];
        let mut cursor = Cursor::new(&tokens);

        assert_eq!(cursor.peek_previous(), None);
        assert_eq!(cursor.advance(), Some(&tokens[0]));
        assert_eq!(cursor.peek_previous(), Some(&tokens[0]));

        cursor.reset();
        assert_eq!(cursor.peek_previous(), None);
    }

    #[test]
    fn advances_only_for_matching_kinds() {
        let tokens = [Plus::new("+", Position::default()).into()];
        let mut cursor = Cursor::new(&tokens);

        assert!(cursor.check(TokenKind::Plus));
        assert_eq!(cursor.advance_if(&[TokenKind::Minus]), None);
        assert_eq!(cursor.current(), 0);
        assert_eq!(
            cursor.advance_if(&[TokenKind::Minus, TokenKind::Plus]),
            Some(&tokens[0]),
        );
        assert!(!cursor.check(TokenKind::Plus));
        assert_eq!(cursor.advance_if(&[TokenKind::Plus]), None);
        assert_eq!(cursor.current(), 1);
    }
}
