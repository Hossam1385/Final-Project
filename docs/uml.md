# UML Class Diagram

```mermaid
classDiagram
    class Node {
        -string name
        -Node* parent
        -map children
        +getName() string
        +setName(string)
        +getParent() Node*
        +setParent(Node*)
        +getChildren()
        +isDescendantOf(Node*) bool
        +isDirectory()* bool
        +isFile()* bool
        +size()* size_t
        +getContent()* string
        +setContent(string)*
        +appendContent(string)*
    }

    class File {
        -string content
        +isDirectory() bool
        +isFile() bool
        +size() size_t
        +getContent() string
        +setContent(string)
        +appendContent(string)
    }

    class Directory {
        +isDirectory() bool
        +isFile() bool
        +size() size_t
        +getContent() string
        +setContent(string)
        +appendContent(string)
    }

    class Command {
        <<abstract>>
        +execute(ParsedLine, ShellState)*
        +name()* string
        #hasOption(ParsedLine, char) bool
        #resolve(string, ShellState) Node*
    }

    class PwdCommand
    class CdCommand
    class LsCommand
    class FileCommand
    class MvCommand
    class NanoCommand
    class ExitCommand
    class BigDashColorCommand

    class ShellState {
        +Node* root
        +Node* cwd
        +Node* home
        +bool running
        +FileSystem* fs
        +istream* in
        +ostream* out
        +bool colorEnabled
    }

    class FileSystem {
        -Node* root
        -Node* home
        +getRoot() Node*
        +getHome() Node*
        +resolve(string, Node*) Node*
        +getAbsolutePath(Node*) string
        +getDisplayPath(Node*) string
    }

    class Shell {
        -FileSystem fs
        -ShellState state
        -map commands
        +run()
    }

    Node <|-- File
    Node <|-- Directory
    Command <|-- PwdCommand
    Command <|-- CdCommand
    Command <|-- LsCommand
    Command <|-- FileCommand
    Command <|-- MvCommand
    Command <|-- NanoCommand
    Command <|-- ExitCommand
    Command <|-- BigDashColorCommand
    Shell --> FileSystem
    Shell --> ShellState
    Shell --> Command
    FileSystem --> Node
```