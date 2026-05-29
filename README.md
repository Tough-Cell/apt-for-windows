# Apt for Windows

An `apt.exe` tool written in **C** for Windows.  
It provides a Linux-style `apt` command experience using **Scoop** as the backend.

\---

## Build

Requires **MinGW-w64** or **MSYS2**.

```bat
gcc apt.c -o apt.exe -static -ladvapi32 -lshell32 -luser32
```

\---

## Install

1.Download the `apt.exe` from the [Release Page](https://github.com/Tough-Cell/apt-for-windows/releases/tag/apt) or build it from source code.

2. Copy `apt.exe` to a directory in your PATH, for example:

```bat
move apt.exe C:\\Windows\\System32
```

Or add its folder to:

```
System Properties → Environment Variables → PATH
```

\---

## Usage

```bat
apt install git
apt remove nodejs
apt search python
apt update
```

\---

## Notes

* This tool is a **frontend wrapper**, not a real package manager.
* Scoop must be installed and available in PATH.
* If you see 'apt: error: you must be root to perform this command.', than you need to **run apt with admin**, you can use gsudo to do that:
```bat
scoop install gsudo
sudo apt ...
```
