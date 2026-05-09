# Template Document Generator

CLI utility in C++ for generating text documents from a template and a simple `key=value` data file.

## Features

- Replaces placeholders in the form `{{ variable_name }}`
- Reads variables from a plain-text data file
- Supports output to file or stdout
- Handles invalid input and syntax errors with explicit exit codes

## Tech Stack

- C++
- File I/O
- String parsing
- Command-line interface

## Usage

```bash
generator --template=template.txt --data=data.dat --output=result.txt
```

## Project Structure

- `main.cpp` — core generator logic
- `example/` — sample input and output files
- `tests/` — automated checks

## Notes

This project focuses on manual parsing, validation, and text processing without relying on high-level containers or regex.
