# ⚡ MiniLang Compiler

## A Tiny Programming Language Compiler in C

---

## 📖 Overview

MiniLang Compiler is a complete, educational compiler implementation for a custom programming language called "MiniLang". It demonstrates all major compiler phases including lexical analysis, syntax analysis, semantic analysis, symbol table management, intermediate code generation (Three Address Code), and target code generation (Pseudo Assembly).

The compiler is written entirely in **C** with a **manually implemented lexer** and **recursive descent parser** – no Flex, Bison, or other external tools are used.

---

## 🎯 Features

### Compiler Phases
- ✅ **Lexical Analysis** - Hand-written tokenizer
- ✅ **Syntax Analysis** - Recursive descent parser
- ✅ **Semantic Analysis** - Type checking and validation
- ✅ **Symbol Table** - Variable tracking with initialization status
- ✅ **Three Address Code (TAC)** - Intermediate representation
- ✅ **Pseudo Assembly** - Target code generation
- ✅ **Error Handling** - Clear error messages with line numbers

### Language Features
- **Data Types:** `INT`, `FLOAT`
- **Variables:** Declaration and assignment
- **Control Flow:** `IF-THEN-ELSE`, `WHILE` loops
- **Operators:** Arithmetic (`+`, `-`, `*`, `/`), Relational (`==`, `!=`, `<`, `>`, `<=`, `>=`)
- **I/O:** `PRINT`, `READ`
- **Comments:** Single-line with `#`

---

## 📁 Project Structure
