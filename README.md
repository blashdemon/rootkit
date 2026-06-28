# 👻 Master of Shadows – C++ Rootkit

**Standalone C++ Rootkit** – designed for deep kernel control, stealth, and digital vanishing.

---

## 🎯 **Role**
Kernel Controller – manipulates system parameters, hides itself, rewrites system behavior, and erases all traces.

---

## ⚡ **Capabilities**

| Ability | Description |
|---------|-------------|
| **Kernel Control** | Modifies kernel parameters (hostname, panic, printk, swappiness) to maintain control and hide activity. |
| **Invisible Presence** | Masquerades as `[kworker/0:2]`, moves its binary to `/tmp/.sys_update`, and hides all flags and logs. |
| **System Rewrite** | Blocks security domains (AV updates) in `/etc/hosts`, disables cron, and alters systemd timeouts. |
| **Ghost Mode** | Completely clears `/var/log` (syslog, auth, wtmp, lastlog) and all bash/zsh histories. |
| **Hardware Manipulation** | Monitors RAM (`/proc/meminfo`), raw disk access (`/dev/sda`), and GPU devices (`lspci`) – simulated deep hardware interaction. |

---

## ⚠️ **Disclaimer**

> **For educational and authorized security research only.**  
> Unauthorised use, especially on production systems, is illegal.  
> This software is provided as-is; the author assumes no responsibility for misuse.

---

## 📦 **Requirements**

- **Compiler:** `g++` (C++11 or later)
- **Root privileges** for full kernel manipulation simulation
- **Linux/Unix** environment (uses POSIX and procfs)

---

## 🔧 **Compilation**

```bash
g++ -O2 -Wall -pthread -o rootkit_shadows rootkit_shadows.cpp
