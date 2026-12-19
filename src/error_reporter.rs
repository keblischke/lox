//! Error reporting for the Lox interpreter.

/// Tracks whether an error has occurred and reports errors to standard error.
#[derive(Debug)]
pub struct ErrorReporter {
    /// Whether an error has been reported since the last reset.
    had_error: bool,
}

impl ErrorReporter {
    /// Creates a new error reporter with no errors recorded.
    ///
    /// # Returns
    ///
    /// A new [`ErrorReporter`] with its error flag cleared.
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::error_reporter::ErrorReporter;
    /// let reporter = ErrorReporter::new();
    /// ```
    pub fn new() -> Self {
        Self { had_error: false }
    }

    /// Returns whether an error has been reported since the last reset.
    ///
    /// # Returns
    ///
    /// Whether an error has been reported.
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::error_reporter::ErrorReporter;
    /// let reporter = ErrorReporter::new();
    ///
    /// assert!(!reporter.had_error());
    /// ```
    pub fn had_error(&self) -> bool {
        self.had_error
    }

    /// Clears the recorded error flag.
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::error_reporter::ErrorReporter;
    /// let mut reporter = ErrorReporter::new();
    /// reporter.report("Unexpected token", 1, 1);
    ///
    /// reporter.reset();
    ///
    /// assert!(!reporter.had_error());
    /// ```
    pub fn reset(&mut self) {
        self.had_error = false;
    }

    /// Reports an error at the specified source position.
    ///
    /// # Arguments
    ///
    /// * `message` - The description of the error.
    /// * `line` - The one-based source line where the error occurred.
    /// * `column` - The one-based source column where the error occurred.
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::error_reporter::ErrorReporter;
    /// let mut reporter = ErrorReporter::new();
    /// reporter.report("Unexpected token", 3, 5);
    ///
    /// assert!(reporter.had_error());
    /// ```
    pub fn report(&mut self, message: &str, line: usize, column: usize) {
        self.had_error = true;

        eprintln!("Error at {line}:{column} -> {message}");
    }
}
