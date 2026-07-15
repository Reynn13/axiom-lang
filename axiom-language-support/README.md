# Axiom Language Support

Syntax highlighting and basic editor configuration for Axiom files in Visual Studio Code.

## Supported syntax

- Variables, callable identifiers, and Axiom builtins
- Strings, integers, and `true` / `false`
- `//` line comments
- Type names inside `$type(...)`
- Grouping, blocks, separators, and the `>` apply operator

## Install locally

1. Copy this folder to your VS Code extensions directory, or package it with `vsce package`.
2. Install the resulting `.vsix` from **Extensions: Install from VSIX...**.
3. Open a `.axiom` or `.ax` file and choose **Axiom** as the language mode if needed.

## Example

```axiom
$decl(answer, 42);
$decl(message, "hello");
$def($type(Number), $double, {
  $id(value, $type(Number)) > $call($multiply, value, 2)
});

// Apply a callable to the declared value
answer > $double;
```
