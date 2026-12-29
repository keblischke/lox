use super::groups::Keyword;
use super::types::*;
use crate::source::Position;

/// Returns the keyword at the given position, or `None` for an ordinary identifier.
pub fn lookup_keyword(word: &str, position: Position) -> Option<Keyword<'_>> {
    Some(match word {
        "and" => And::new(word, position).into(),
        "class" => Class::new(word, position).into(),
        "else" => Else::new(word, position).into(),
        "false" => False::new(word, position).into(),
        "for" => For::new(word, position).into(),
        "fun" => Fun::new(word, position).into(),
        "if" => If::new(word, position).into(),
        "nil" => Nil::new(word, position).into(),
        "not" => Not::new(word, position).into(),
        "or" => Or::new(word, position).into(),
        "print" => Print::new(word, position).into(),
        "return" => Return::new(word, position).into(),
        "super" => Super::new(word, position).into(),
        "this" => This::new(word, position).into(),
        "true" => True::new(word, position).into(),
        "var" => Var::new(word, position).into(),
        "while" => While::new(word, position).into(),
        _ => return None,
    })
}
