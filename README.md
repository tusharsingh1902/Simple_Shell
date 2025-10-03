# 🐚 MiniShell – A Simple UNIX-like Shell in C++

This project is a custom command-line shell built in **C++** that mimics basic functionality of a UNIX shell. It supports running commands, foreground and background process handling, signal handling (like `Ctrl+C`), and built-in commands like `cd` and `exit`.

---

## ✨ Features

- **Command Execution**: Run standard UNIX commands using `execvp()`.
- **Foreground & Background Processes**:
  - Run in foreground (default).
  - Append `&` to run in background.
  - Shell notifies when background jobs finish.
- **Signal Handling**:
  - Handles `Ctrl+C (SIGINT)` gracefully.
  - Forwards `SIGINT` to the current foreground process.
- **Built-in Commands**:
  - `cd <dir>` – Change working directory.
  - `exit` – Exit the shell (kills all background jobs first).
- **Prompt**:
  - Displays the current working directory before each command.

---

## 📂 Project Structure

```
.
├── minishell.cpp    # Main source code
└── README.md        # Documentation
```

---

## ⚙️ Compilation & Usage

### 1. Compile
```bash
g++ minishell.cpp -o minishell
```

### 2. Run
```bash
./minishell
```

---

## 🖥️ Example Usage

```bash
/home/user $ ls
Documents Downloads minishell.cpp

/home/user $ cd Documents

/home/user/Documents $ gedit file.txt & 
Shell: Background process started with PID 12345

/home/user/Documents $ 
Shell: Background process 12345 finished
```

---

## 🚀 Planned Improvements
- Implement more built-in commands (`pwd`, `echo`, etc.).
- Support I/O redirection (`>`, `<`) and pipes (`|`).
- Add job control (`jobs`, `fg`, `bg`).
- Better error handling and memory safety.

---

## 🛠️ Technologies Used
- **C++** (system calls, process management)
- **UNIX/Linux APIs** (`fork`, `execvp`, `waitpid`, `kill`, `signal`)

---

## 🤝 Contributing
Pull requests are welcome! If you’d like to add features or fix bugs, feel free to fork this repo and open a PR.

---

## 📜 License
This project is open source under the **MIT License**.  
