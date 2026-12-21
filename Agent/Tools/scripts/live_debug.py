"""
实时调试脚本 - 附加到 UE 进程并设置断点
用法: python live_debug.py [breakpoint_function]
"""
import subprocess
import sys
import os
import time
import json

PLUGIN_ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
CDB_PATH = r"C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\cdb.exe"
SYM_PATH = os.path.join(PLUGIN_ROOT, "Binaries", "Win64") + ";srv*"
OUTPUT_DIR = os.path.join(PLUGIN_ROOT, "Agent", "Tools", "debug_output")

def get_ue_pid():
    """获取 UnrealEditor 进程 ID"""
    result = subprocess.run(
        ["powershell", "-Command", 
         "Get-Process -Name 'UnrealEditor*' | Select-Object -First 1 -ExpandProperty Id"],
        capture_output=True, text=True
    )
    if result.returncode == 0 and result.stdout.strip():
        return int(result.stdout.strip())
    return None

def create_breakpoint_script(bp_func, output_file):
    """创建 cdb 断点脚本"""
    # 断点命中时执行的命令：打印堆栈、局部变量，然后继续
    bp_commands = f'''
.sympath {SYM_PATH}
.reload /f
bp UnrealEditor_VexKit!{bp_func} ".echo === BREAKPOINT HIT ===; kpn 30; .echo === LOCAL VARS ===; dv /t; .echo === CONTINUE ===; gc"
bl
.echo Breakpoints set. Running...
g
'''
    return bp_commands

def run_debug_session(pid, bp_func, timeout=60):
    """运行调试会话"""
    os.makedirs(OUTPUT_DIR, exist_ok=True)
    timestamp = time.strftime("%Y%m%d_%H%M%S")
    output_file = os.path.join(OUTPUT_DIR, f"debug_{timestamp}.txt")
    
    script = create_breakpoint_script(bp_func, output_file)
    script_file = os.path.join(OUTPUT_DIR, f"script_{timestamp}.txt")
    
    with open(script_file, 'w') as f:
        f.write(script)
    
    print(f"[*] Attaching to PID {pid}")
    print(f"[*] Breakpoint: {bp_func}")
    print(f"[*] Script: {script_file}")
    print(f"[*] Timeout: {timeout}s")
    print("[*] Waiting for breakpoint hit... (Ctrl+C to stop)")
    
    try:
        result = subprocess.run(
            [CDB_PATH, "-p", str(pid), "-cf", script_file],
            capture_output=True, text=True, timeout=timeout
        )
        with open(output_file, 'w') as f:
            f.write(result.stdout)
            if result.stderr:
                f.write("\n=== STDERR ===\n")
                f.write(result.stderr)
        print(f"[+] Output saved to: {output_file}")
        return output_file
    except subprocess.TimeoutExpired:
        print(f"[-] Timeout after {timeout}s")
        return None
    except KeyboardInterrupt:
        print("\n[*] Interrupted by user")
        return None

def main():
    bp_func = sys.argv[1] if len(sys.argv) > 1 else "UVexKitNodeCircleSpline::Cook"
    timeout = int(sys.argv[2]) if len(sys.argv) > 2 else 120
    
    pid = get_ue_pid()
    if not pid:
        print("[-] UnrealEditor process not found")
        sys.exit(1)
    
    print(f"[+] Found UnrealEditor PID: {pid}")
    run_debug_session(pid, bp_func, timeout)

if __name__ == "__main__":
    main()
