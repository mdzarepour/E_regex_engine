# RegexEngine

A C++17 regular-expression lexer built with Visual Studio. The current program
tokenizes a regular-expression pattern and represents the results with token
types and source positions.

## Project layout

- `RegexEngine/` — Visual Studio C++ project
- `RegexEngine/src/` — application, lexer, and token implementation
- `docs/` — lexer flowchart and project documentation assets

## Build

Open `RegexEngine.sln` in Visual Studio with the C++ desktop development
workload installed, then build the `RegexEngine` project. The project uses the
Visual Studio v142 toolset and C++17.

The lexer flowchart is available at [docs/lexer-flowchart.svg](docs/lexer-flowchart.svg).
