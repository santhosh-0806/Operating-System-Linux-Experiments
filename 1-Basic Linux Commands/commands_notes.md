# Basic Linux Commands

## File & Directory Operations
| Command | Description |
|---------|-------------|
| `ls -la` | List all files with details |
| `cd <dir>` | Change directory |
| `pwd` | Print working directory |
| `mkdir <dir>` | Create directory |
| `rmdir <dir>` | Remove empty directory |
| `rm -rf <dir>` | Remove directory recursively |
| `cp <src> <dst>` | Copy file/directory |
| `mv <src> <dst>` | Move/rename |
| `touch <file>` | Create empty file |
| `cat <file>` | Display file content |
| `more / less` | Page through file |
| `head -n <file>` | First n lines |
| `tail -n <file>` | Last n lines |

## Process Management
| Command | Description |
|---------|-------------|
| `ps aux` | List all processes |
| `top / htop` | Live process monitor |
| `kill <pid>` | Kill process by PID |
| `killall <name>` | Kill by name |
| `bg / fg` | Background / foreground job |
| `jobs` | List background jobs |

## Permissions
| Command | Description |
|---------|-------------|
| `chmod 755 <file>` | Set permissions |
| `chown user:group <file>` | Change owner |
| `umask` | Default permission mask |

## Networking
| Command | Description |
|---------|-------------|
| `ping <host>` | Check connectivity |
| `ifconfig / ip a` | Network interfaces |
| `netstat -tuln` | Open ports |
| `ssh user@host` | Remote login |
| `scp <file> user@host:<path>` | Secure copy |

## Disk & System Info
| Command | Description |
|---------|-------------|
| `df -h` | Disk usage |
| `du -sh <dir>` | Directory size |
| `free -h` | Memory usage |
| `uname -a` | Kernel info |
| `whoami` | Current user |
| `date` | Current date/time |
