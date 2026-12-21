#!/usr/bin/env python3
"""
UE进程健康检测工具
检测UE进程状态：运行中、挂起(fatal)、已退出、已崩溃
"""

import subprocess
import os
import json
from datetime import datetime
from pathlib import Path

def _resolve_project_root() -> Path:
    env_root = os.getenv('UE_PROJECT_ROOT')
    if env_root:
        return Path(env_root)
    script_path = Path(__file__).resolve()
    for parent in script_path.parents:
        if any(parent.glob('*.uproject')):
            return parent
    return script_path.parents[5] if len(script_path.parents) > 5 else script_path.parent

def _resolve_log_file(project_root: Path) -> str:
    logs_dir = project_root / 'Saved' / 'Logs'
    uprojects = list(project_root.glob('*.uproject'))
    if uprojects:
        candidate = logs_dir / f'{uprojects[0].stem}.log'
        if candidate.exists():
            return str(candidate)
    if logs_dir.exists():
        logs = sorted(logs_dir.glob('*.log'), key=lambda p: p.stat().st_mtime, reverse=True)
        if logs:
            return str(logs[0])
    return str(logs_dir / 'UnrealEditor.log')

_PROJECT_ROOT_PATH = _resolve_project_root()
PROJECT_ROOT = str(_PROJECT_ROOT_PATH)
CRASHES_DIR = os.path.join(PROJECT_ROOT, 'Saved', 'Crashes')
LOG_FILE = _resolve_log_file(_PROJECT_ROOT_PATH)

def get_ue_processes() -> list[dict]:
    """获取所有UE进程信息"""
    try:
        # 使用tasklist更简单可靠
        result = subprocess.run(
            ['tasklist', '/FI', 'IMAGENAME eq UnrealEditor.exe', '/FO', 'CSV'],
            capture_output=True, text=True, timeout=10
        )
        processes = []
        for line in result.stdout.strip().split('\n'):
            if 'UnrealEditor.exe' in line:
                # CSV格式: "Image Name","PID","Session Name","Session#","Mem Usage"
                parts = line.replace('"', '').split(',')
                if len(parts) >= 2:
                    processes.append({
                        'pid': parts[1].strip(),
                        'cmdline': '',
                        'created': ''
                    })
        return processes
    except Exception as e:
        return []

def check_ue_window_responding(pid: int) -> bool:
    """检查UE窗口是否响应（非挂起状态）"""
    try:
        # 使用tasklist检查进程状态
        result = subprocess.run(
            ['tasklist', '/FI', f'PID eq {pid}', '/FO', 'CSV', '/V'],
            capture_output=True, text=True, timeout=5
        )
        # 检查Status列，"Not Responding"表示挂起
        if 'Not Responding' in result.stdout:
            return False
        return True
    except:
        return True  # 无法确定时假设响应

def find_fatal_window() -> str | None:
    """查找UE Fatal Error窗口"""
    try:
        # 使用PowerShell查找包含"Fatal"或"Crash"的窗口
        ps_script = '''
        Add-Type @"
        using System;
        using System.Runtime.InteropServices;
        using System.Text;
        public class Win32 {
            [DllImport("user32.dll")]
            public static extern bool EnumWindows(EnumWindowsProc lpEnumFunc, IntPtr lParam);
            [DllImport("user32.dll")]
            public static extern int GetWindowText(IntPtr hWnd, StringBuilder lpString, int nMaxCount);
            [DllImport("user32.dll")]
            public static extern bool IsWindowVisible(IntPtr hWnd);
            public delegate bool EnumWindowsProc(IntPtr hWnd, IntPtr lParam);
        }
"@
        $windows = @()
        $callback = [Win32+EnumWindowsProc]{
            param($hWnd, $lParam)
            if ([Win32]::IsWindowVisible($hWnd)) {
                $sb = New-Object System.Text.StringBuilder 256
                [Win32]::GetWindowText($hWnd, $sb, 256) | Out-Null
                $title = $sb.ToString()
                if ($title -match "Fatal|Crash|Error|Assert") {
                    $script:windows += $title
                }
            }
            return $true
        }
        [Win32]::EnumWindows($callback, [IntPtr]::Zero) | Out-Null
        $windows | ConvertTo-Json
        '''
        result = subprocess.run(
            ['powershell', '-NoProfile', '-Command', ps_script],
            capture_output=True, text=True, timeout=10
        )
        if result.stdout.strip():
            windows = json.loads(result.stdout.strip())
            if windows:
                return windows[0] if isinstance(windows, list) else windows
    except Exception as e:
        pass
    return None

def get_latest_crash() -> dict | None:
    """获取最新的崩溃信息"""
    if not os.path.exists(CRASHES_DIR):
        return None
    
    crash_dirs = []
    for name in os.listdir(CRASHES_DIR):
        path = os.path.join(CRASHES_DIR, name)
        if os.path.isdir(path) and name.startswith('UECC-'):
            crash_dirs.append((path, os.path.getmtime(path)))
    
    if not crash_dirs:
        return None
    
    # 按修改时间排序，获取最新
    crash_dirs.sort(key=lambda x: x[1], reverse=True)
    latest_path = crash_dirs[0][0]
    latest_time = datetime.fromtimestamp(crash_dirs[0][1])
    
    # 读取CrashContext
    context_file = os.path.join(latest_path, 'CrashContext.runtime-xml')
    error_msg = ''
    if os.path.exists(context_file):
        try:
            with open(context_file, 'r', encoding='utf-8', errors='ignore') as f:
                content = f.read()
                # 提取ErrorMessage
                import re
                match = re.search(r'<ErrorMessage>(.*?)</ErrorMessage>', content, re.DOTALL)
                if match:
                    error_msg = match.group(1)[:500]
        except:
            pass
    
    return {
        'path': latest_path,
        'time': latest_time.isoformat(),
        'error': error_msg
    }

def check_log_for_fatal() -> str | None:
    """检查日志文件中的Fatal错误"""
    if not os.path.exists(LOG_FILE):
        return None
    
    try:
        with open(LOG_FILE, 'r', encoding='utf-8', errors='ignore') as f:
            # 读取最后10KB
            f.seek(0, 2)
            size = f.tell()
            f.seek(max(0, size - 10240))
            content = f.read()
            
            # 查找Fatal关键字
            lines = content.split('\n')
            for line in reversed(lines):
                if 'Fatal' in line or 'FATAL' in line or 'Assertion failed' in line:
                    return line[:200]
    except:
        pass
    return None

def get_health_status() -> dict:
    """获取UE健康状态"""
    status = {
        'timestamp': datetime.now().isoformat(),
        'ue_running': False,
        'ue_responding': True,
        'ue_pid': None,
        'fatal_window': None,
        'latest_crash': None,
        'log_fatal': None,
        'diagnosis': 'unknown'
    }
    
    # 1. 检查UE进程
    processes = get_ue_processes()
    if processes:
        status['ue_running'] = True
        status['ue_pid'] = processes[0]['pid']
        
        # 2. 检查进程是否响应
        try:
            pid = int(processes[0]['pid'])
            status['ue_responding'] = check_ue_window_responding(pid)
        except:
            pass
    
    # 3. 检查Fatal窗口
    fatal_win = find_fatal_window()
    if fatal_win:
        status['fatal_window'] = fatal_win
    
    # 4. 检查最新崩溃
    crash = get_latest_crash()
    if crash:
        status['latest_crash'] = crash
    
    # 5. 检查日志Fatal
    log_fatal = check_log_for_fatal()
    if log_fatal:
        status['log_fatal'] = log_fatal
    
    # 诊断
    if not status['ue_running']:
        if status['latest_crash']:
            # 检查崩溃是否是最近的（5分钟内）
            try:
                crash_time = datetime.fromisoformat(status['latest_crash']['time'])
                if (datetime.now() - crash_time).total_seconds() < 300:
                    status['diagnosis'] = 'crashed_recently'
                else:
                    status['diagnosis'] = 'not_running'
            except:
                status['diagnosis'] = 'not_running'
        else:
            status['diagnosis'] = 'not_running'
    elif status['fatal_window']:
        status['diagnosis'] = 'fatal_dialog'
    elif not status['ue_responding']:
        status['diagnosis'] = 'not_responding'
    else:
        status['diagnosis'] = 'healthy'
    
    return status

def main():
    import sys
    status = get_health_status()
    
    # 输出JSON
    print(json.dumps(status, indent=2, ensure_ascii=False))
    
    # 返回码
    if status['diagnosis'] == 'healthy':
        sys.exit(0)
    elif status['diagnosis'] == 'not_running':
        sys.exit(1)
    elif status['diagnosis'] in ('fatal_dialog', 'not_responding', 'crashed_recently'):
        sys.exit(2)
    else:
        sys.exit(3)

if __name__ == '__main__':
    main()
