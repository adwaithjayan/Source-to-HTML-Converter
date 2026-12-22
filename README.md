# Source to HTML Converter in C

[![Live Demo](https://img.shields.io/badge/Live-Demo-00E5FF?style=for-the-badge&logo=github)](https://adwaithjayan.github.io/Source-to-HTML-Converter/)

A command-line application written in C that converts C source files into standalone, syntax-highlighted HTML pages. Developed as part of the Emertxe C programming project series to demonstrate lexical analysis, file handling, modular programming and error handling.

The generated HTML uses a high-contrast Neon theme with a pure black background and optional line numbering. It can be viewed in any modern web browser without external CSS or JavaScript dependencies.

## Live Demo

The demo showcases a Student Grade Calculator written in C, converted into a syntax-highlighted HTML page using the Neon theme and line numbering.

- [View live demo](https://adwaithjayan.github.io/Source-to-HTML-Converter/)
- [View original C source](docs/sample.c)
- [View generated HTML](docs/index.html)

## Features

- Recognises the 32 traditional C keywords, identifiers and function-like names.
- Highlights basic numeric constants, string literals, character literals, operators and special symbols.
- Highlights single-line comments, multiline comments and preprocessor directives, including backslash-newline continuations.
- Escapes HTML special characters to preserve source code as text.
- Preserves indentation, tabs and line breaks.
- Supports optional line numbering using `-n`.
- Generates `output.html` by default or accepts a custom HTML filename.
- Reports file I/O errors, oversized tokens and unterminated literals or multiline comments.
- Uses separate HTML templates for easy theme customisation.

## Project Structure

```text
Source-to-HTML-Converter/
├── main.c                 # Application flow and resource cleanup
├── main.h                 # Shared structure, macros and declarations
├── file_handler.c         # Argument validation and file handling
├── converter.c            # Source-to-HTML conversion logic
├── html_writer.c          # HTML escaping and syntax highlighting
├── token_extractor.c      # Token extraction
├── token_classifier.c     # Token classification
├── template/
│   ├── header.html        # HTML header and embedded CSS
│   └── footer.html        # Closing HTML tags
├── docs/
│   ├── sample.c           # Student Grade Calculator demo source
│   └── index.html         # Generated GitHub Pages demo
├── Makefile               # Build and cleanup commands
└── README.md              # Project documentation
```

## Requirements

- GCC or a compatible C compiler
- GNU Make (optional, for building with the Makefile)
- A modern web browser

The application uses only the standard C headers `stdio.h`, `stdlib.h`, `string.h` and `ctype.h`.

## Compilation

From the project directory, run:

```bash
make
```

Alternatively, compile manually:

```bash
gcc main.c file_handler.c converter.c html_writer.c token_extractor.c token_classifier.c -o source_to_html
```

## Usage

```bash
./source_to_html <source.c> [output.html] [-n]
```

| Argument | Description |
| --- | --- |
| `source.c` | Required C source file |
| `output.html` | Optional destination file; defaults to `output.html` |
| `-n` | Enables line numbering |

### Examples

```bash
# Default output
./source_to_html docs/sample.c

# Default output with line numbers
./source_to_html docs/sample.c -n

# Custom output
./source_to_html docs/sample.c result.html

# Custom output with line numbers
./source_to_html docs/sample.c result.html -n
```

Run the executable from the project directory so it can locate `template/header.html` and `template/footer.html`. The destination file is created automatically. An existing destination file is overwritten.

## How It Works

1. Validate command-line arguments and file extensions.
2. Open the source file and destination HTML file.
3. Copy the HTML header and embedded CSS into the destination.
4. Read the source character by character and extract tokens.
5. Classify tokens and wrap them in HTML spans with appropriate CSS classes.
6. Escape HTML special characters and preserve source formatting, adding line numbers if requested.
7. Copy the HTML footer, close the files and release allocated memory.

## Syntax Highlighting Theme

| Token | Colour |
| --- | --- |
| Background | `#000000` |
| Keyword | `#FF4081` |
| Identifier | `#FFFFFF` |
| Number | `#00E5FF` |
| String | `#39FF14` |
| Character | `#FF9100` |
| Comment | `#78909C` |
| Preprocessor | `#FFFF00` |
| Operator | `#E040FB` |
| Symbol | `#FFEA00` |
| Function | `#00BFFF` |
| Line number | `#666666` |

Edit the CSS in `template/header.html` to customise the appearance without modifying the C conversion logic.

## Viewing the Output

Open the generated HTML file in a browser. On Linux desktops with `xdg-open` available:

```bash
xdg-open output.html
```

### Optional Local Web Server

With Python 3 installed, run the following from the project directory:

```bash
python3 -m http.server 8000 --bind 127.0.0.1
```

Visit [http://localhost:8000/output.html](http://localhost:8000/output.html). Press `Ctrl+C` to stop the server. Python is optional and is not a dependency of the converter.

## Generate and Publish the Demo

From the project root, with `sample.c` saved in `docs/`, run:

```bash
make
./source_to_html docs/sample.c docs/index.html -n
```

Open `docs/index.html` in a browser to preview the result. Commit both `docs/sample.c` and `docs/index.html` to the repository.

To publish the demo using GitHub Pages:

1. Open the repository on GitHub and navigate to **Settings → Pages**.
2. Under **Build and deployment**, choose **Deploy from a branch**.
3. Select the `main` branch and `/docs` folder, then save.
4. Once deployment succeeds, open `https://adwaithjayan.github.io/Source-to-HTML-Converter/`.

GitHub Pages serves the generated HTML as a static website; it does not execute the C application. Regenerate and commit `docs/index.html` whenever the demo changes.

## Error Handling

The application uses return statuses to report success or failure, checks file operations and token buffer limits, and releases allocated resources on failure paths. Invalid arguments, unsupported file extensions and unterminated literals or multiline comments are reported through error messages.

## Limitations

- This is a syntax highlighter, not a compiler or a full C syntax validator.
- Keyword recognition is limited to the 32 traditional C keywords.
- Numeric extraction does not fully support scientific notation or all numeric suffixes.
- Function and preprocessor identification use simplified lexical rules.
- Buffered tokens are limited to 1023 bytes plus a null terminator.
- A failed conversion may leave a partial HTML file.
- Existing output files are overwritten; the application does not detect file aliases or protect templates from accidental overwriting.

## Clean Build

```bash
make clean
```

## Concepts Demonstrated

C programming, structures, pointers, dynamic memory allocation, file handling, command-line arguments, lexical analysis, modular programming, HTML generation and Makefiles.

## Acknowledgements

Developed as part of the Emertxe C programming project series.
