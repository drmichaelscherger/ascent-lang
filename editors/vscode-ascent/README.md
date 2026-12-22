# ASCent Language Support for Visual Studio Code

This declarative extension provides syntax highlighting and basic editor behavior for ASCent v0.2 source files using the `.asc` suffix.

## Features

- ASCent reserved words and predefined identifiers
- Routine and constant-definition names
- Integer and real literals
- String literals and ASCent escape sequences
- Nested `/* ... */` block comments
- Arithmetic, comparison, logical, and bitwise operators
- Bracket matching, automatic closing, and block-comment toggling

The extension follows `docs/ASCent-Language-Specification-v0.2.md` in the repository root. It provides lexical highlighting only; it does not compile ASCent or perform semantic validation.

## Test in an Extension Development Host

1. Open this `editors/vscode-ascent` directory as the workspace in Visual Studio Code.
2. Press `F5` and choose **Run ASCent Language Extension** if prompted.
3. In the Extension Development Host, open `tests/run/null.asc` from the repository root.
4. Confirm that the language mode shown in the status bar is **ASCent**.

Use **Developer: Inspect Editor Tokens and Scopes** from the Command Palette to inspect the TextMate scopes assigned by the grammar.

## Package and install locally

With Node.js and the VS Code Extension Manager installed, run these commands from this directory:

```sh
npx @vscode/vsce package
code --install-extension ascent-language-0.2.0.vsix
```

Uninstall the old `asc-redux.asc-language` extension before installing the renamed extension to avoid duplicate language registrations. Reload Visual Studio Code after installation.
