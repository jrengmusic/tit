# TIT: Terminal Interface for git

**Version 0.0.1**

You see this guide because you ran `tit --help` or ran `tit` without a terminal.

## Command Line

| Command          | Result                                                            | Exit |
| :--------------- | :---------------------------------------------------------------- | :--- |
| `tit`           | Opens the terminal interface (or prints this guide off terminal). | 0    |
| `tit --help`    | Prints this guide.                                                | 0    |
| `tit --version` | Prints `tit 0.0.1 (<commit>)`.                      | 0    |
| `tit <other>`   | Prints `tit: <other>: unknown flag` on stderr.                   | 1    |

On a terminal, tit clears the screen first.
