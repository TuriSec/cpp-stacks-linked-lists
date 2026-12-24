# cpp-stacks-linked-lists

## Assignment 2: Stacks

Compile and run either program from the repository root:

```sh
g++ -std=c++11 assignment-2/Q1.cpp -o q1 && ./q1 assignment-2/input1.txt
g++ -std=c++11 assignment-2/Q2.cpp -o q2 && ./q2 assignment-2/input2.txt
```

### Q1: Call stack simulator

The input is a line-oriented description. Set a positive fixed memory limit,
define functions with `function`/`end`, and use `call` both in function bodies
and at top level:

```text
memory 4
function main
call worker repeat 1 + 1 if true
call missing if false
end
function worker
end
call main
```

`repeat` accepts non-negative integer expressions using `+`, `-`, `*`, `/`,
unary signs, and parentheses. Division truncates toward zero. A condition is
the optional literal `if true` or `if false`; false calls are skipped. Lines
starting with `#` are comments. Duplicate definitions and invalid input are
reported before the simulation; undefined calls, circular calls, and stack
overflow are reported during it. Every stack push and pop is printed along
with the final summary.

### Q2: Source bracket analyzer

The analyzer reports unmatched, mismatched, and unclosed `()`, `[]`, and `{}`.
It ignores brackets in ordinary string and character literals, `//` and
`/* ... */` comments, and preprocessor lines. Diagnostics include line and
column; the summary reports maximum nesting depth and matched pair count.
Raw string literals and multi-line macros are not handled.

## Assignment 3: Circular linked lists

Each assignment includes a class header, implementation, and a small
interactive driver:

```sh
g++ -std=c++11 assignment-3/Q1.cpp assignment-3/Q1_driver.cpp -o hot-potato
g++ -std=c++11 assignment-3/Q2.cpp assignment-3/Q2_driver.cpp -o browser-tabs
```

### Q1: Hot potato game

Commands: `add <name>`, `remove <name>`, `pass <steps>`, `eliminate <count>`,
`play <count>`, `reverse`, `show`, and `quit`. Passing advances the current
player by the requested number of links. Elimination counts the current
player as 1 and selects the following player as current. `play` repeats that
rule until one winner remains.

### Q2: Browser tab manager

Commands: `open <title>`, `close`, `close-right`, `switch <position>`,
`reorder <from> <to>`, `show`, and `quit`. Positions are one-based in the
displayed order starting at the first tab. New tabs open immediately after
the current tab and become current; closing the current tab selects its
right-hand neighbor.