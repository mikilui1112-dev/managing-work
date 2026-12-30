

# Planning and tracking your work with GitHub Projects and Issues

## Abstractttt

Learn how GitHub Issues and project planning capabilities balance structure and flexibility for complex software development. Get hands-on with the redesigned GitHub Issues experience and other enhancements and discover practical techniques for leveraging markdown-based issue templates and custom sections that adapt to your team's unique workflows. Perfect for developers and DevOps practitioners seeking to streamline collaboration without sacrificing visibility or accountability.

## Background 

This lab was created to support Microsoft Build 2025. A version for general public use will be published in a future release.

## Requirements

Currently, this lab requires the environment provided at Microsoft Build 2025.  In the future is should be available for use any GitHub organization.

## Create HTML or SQL code from the command line

Run the interactive helper in Windows PowerShell:

```powershell
.\scripts\Write-Code.ps1
```


Choose HTML or SQL, enter an output file name, and use the chat-style prompt to type multiple lines. The prompt shows the current line and character count.

Use `.save` to save, `.clear` to remove typed code, `.cancel` to close without saving, and `.help` to show commands.

You can also provide options directly:

```powershell
.\scripts\Write-Code.ps1 -Type HTML -Path index.html
.\scripts\Write-Code.ps1 -Type SQL -Path query.sql
```

## Build the C++ HTML desktop editor

The C++ editor is a native Windows desktop app. Build it on Windows with CMake and a C++17 compiler:

```powershell
cmake -S . -B build
cmake --build build
.\build\html-editor.exe
```

The window has a multiline HTML editor, a live line and character count, and Save, Save As, and Clear buttons. Saved files use UTF-8 encoding.

## License 

This project is licensed under the terms of the MIT open source license. Please refer to the [LICENSE](./LICENSE) for the full terms.

## Maintainers 

@chrisreddington @dmckinstry

## Support

Please refer to the SUPPORT.md file for details.
