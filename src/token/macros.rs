/// Declares an enum with shared accessors and conversions from its concrete tokens.
macro_rules! token_enum {
    ($group:ident = $($name:ident)|+) => {
        #[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
        pub enum $group<'source> {
            $($name($name<'source>),)+
        }

        impl<'source> $group<'source> {
            pub const fn lexeme(&self) -> &'source str {
                match self {
                    $(Self::$name(token) => token.lexeme(),)+
                }
            }

            pub const fn position(&self) -> $crate::source::Position {
                match self {
                    $(Self::$name(token) => token.position(),)+
                }
            }
        }

        $(
            impl<'source> From<$name<'source>> for $group<'source> {
                fn from(token: $name<'source>) -> Self {
                    Self::$name(token)
                }
            }
        )+
    };
}

/// Declares concrete token types and the corresponding variants of `Token` and `TokenKind`.
macro_rules! tokens {
    ($($name:ident),+ $(,)?) => {
        $(
            #[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
            pub struct $name<'source> {
                lexeme: &'source str,
                position: $crate::source::Position,
            }

            impl<'source> $name<'source> {
                pub const fn new(
                    lexeme: &'source str,
                    position: $crate::source::Position,
                ) -> Self {
                    Self { lexeme, position }
                }

                pub const fn lexeme(&self) -> &'source str {
                    self.lexeme
                }

                pub const fn position(&self) -> $crate::source::Position {
                    self.position
                }
            }

            impl<'source> TryFrom<Token<'source>> for $name<'source> {
                type Error = Token<'source>;

                fn try_from(token: Token<'source>) -> Result<Self, Self::Error> {
                    match token {
                        Token::$name(value) => Ok(value),
                        _ => Err(token),
                    }
                }
            }
        )+

        $crate::token::macros::token_enum!(Token = $($name)|+);

        /// Identifies a token variant independently of its lexeme and position.
        #[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
        pub enum TokenKind {
            $($name,)+
        }

        impl Token<'_> {
            /// Returns the kind of this token.
            pub const fn kind(&self) -> TokenKind {
                match self {
                    $(Self::$name(_) => TokenKind::$name,)+
                }
            }
        }
    };
}

/// Declares a group with conversions to and from `Token`.
/// `TryFrom` returns the original token in `Err` if it is outside the group.
macro_rules! group {
    ($group:ident = $($name:ident)|+ $(,)?) => {
        $crate::token::macros::token_enum!($group = $($name)|+);

        // Group -> Token
        impl<'source> From<$group<'source>> for Token<'source> {
            fn from(group: $group<'source>) -> Self {
                match group {
                    $($group::$name(token) => Self::$name(token),)+
                }
            }
        }

        // Token -> Group
        impl<'source> TryFrom<Token<'source>> for $group<'source> {
            type Error = Token<'source>;

            fn try_from(token: Token<'source>) -> Result<Self, Self::Error> {
                match token {
                    $(Token::$name(value) => Ok(Self::$name(value)),)+
                    _ => Err(token),
                }
            }
        }
    };
}

pub(super) use group;
pub(super) use token_enum;
pub(super) use tokens;
