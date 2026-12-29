use super::macros::group;
use super::types::*;

group!(UnaryOperator = Not | Minus);

group!(FactorOperator = Slash | Star);

group!(TermOperator = Minus | Plus);

group!(ComparisonOperator = Less | LessEqual | Greater | GreaterEqual);

group!(EqualityOperator = EqualEqual | BangEqual);

group!(
    BinaryOperator = Slash
        | Star
        | Minus
        | Plus
        | Less
        | LessEqual
        | Greater
        | GreaterEqual
        | EqualEqual
        | BangEqual
);

group!(LogicalOperator = And | Or | Not);

group!(Boolean = True | False);

group!(Literal = Number | String | True | False | Nil);

group!(
    Keyword = And
        | Class
        | Else
        | False
        | Fun
        | For
        | If
        | Nil
        | Not
        | Or
        | Print
        | Return
        | Super
        | This
        | True
        | Var
        | While
);

group!(OpeningDelimiter = LeftParen | LeftBrace);

group!(ClosingDelimiter = RightParen | RightBrace);
