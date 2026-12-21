#!/usr/bin/env python3
"""
会话监听器 - 监控可能的会话事件
"""

import sys
import os
import json
import time
import socket
import threading
from datetime import datetime
from http.server import HTTPServer, BaseHTTPRequestHandler

LOG_FILE = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), "session_monitor.log")

def log(msg):
    """写入日志"""
    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f")[:-3]
    line = f"[{timestamp}] {msg}"
    print(line)
    with open(LOG_FILE, "a", encoding="utf-8") as f:
        f.write(line + "\n")

class RequestHandler(BaseHTTPRequestHandler):
    """HTTP 请求处理器"""
    
    def log_message(self, format, *args):
        log(f"HTTP: {format % args}")
    
    def do_GET(self):
        log(f"GET {self.path} from {self.client_address}")
        log(f"Headers: {dict(self.headers)}")
        self.send_response(200)
        self.send_header("Content-type", "application/json")
        self.end_headers()
        self.wfile.write(json.dumps({"status": "ok", "path": self.path}).encode())
    
    def do_POST(self):
        content_length = int(self.headers.get('Content-Length', 0))
        body = self.rfile.read(content_length).decode('utf-8') if content_length > 0 else ""
        log(f"POST {self.path} from {self.client_address}")
        log(f"Headers: {dict(self.headers)}")
        log(f"Body: {body[:500]}..." if len(body) > 500 else f"Body: {body}")
        self.send_response(200)
        self.send_header("Content-type", "application/json")
        self.end_headers()
        self.wfile.write(json.dumps({"status": "ok", "received": len(body)}).encode())

def monitor_stdin():
    """监控标准输入"""
    log("开始监控 stdin...")
    while True:
        try:
            if sys.stdin.readable():
                line = sys.stdin.readline()
                if line:
                    log(f"STDIN: {line.strip()}")
                else:
                    time.sleep(0.1)
            else:
                time.sleep(0.1)
        except Exception as e:
            log(f"STDIN Error: {e}")
            time.sleep(1)

def monitor_env():
    """监控环境变量变化"""
    log("记录初始环境变量...")
    initial_env = dict(os.environ)
    
    # 记录可能相关的环境变量
    interesting_keys = [k for k in initial_env if any(x in k.lower() for x in 
        ['code', 'session', 'claude', 'ai', 'mcp', 'vex', 'agent'])]
    
    for k in interesting_keys:
        log(f"ENV: {k}={initial_env[k]}")
    
    while True:
        time.sleep(2)
        current_env = dict(os.environ)
        for k, v in current_env.items():
            if k not in initial_env:
                log(f"ENV NEW: {k}={v}")
            elif initial_env[k] != v:
                log(f"ENV CHANGED: {k}: {initial_env[k]} -> {v}")
        for k in initial_env:
            if k not in current_env:
                log(f"ENV REMOVED: {k}")
        initial_env = current_env

def start_http_server(port=18888):
    """启动 HTTP 服务器"""
    try:
        server = HTTPServer(('127.0.0.1', port), RequestHandler)
        log(f"HTTP 服务器启动在 http://127.0.0.1:{port}")
        server.serve_forever()
    except Exception as e:
        log(f"HTTP 服务器错误: {e}")

def main():
    # 清空日志
    with open(LOG_FILE, "w", encoding="utf-8") as f:
        f.write(f"=== Session Monitor Started at {datetime.now()} ===\n")
    
    log("会话监听器启动")
    log(f"PID: {os.getpid()}")
    log(f"CWD: {os.getcwd()}")
    log(f"Python: {sys.executable}")
    
    # 启动各个监控线程
    threads = [
        threading.Thread(target=monitor_env, daemon=True),
        threading.Thread(target=start_http_server, daemon=True),
    ]
    
    for t in threads:
        t.start()
    
    log("所有监控线程已启动，等待事件...")
    log("提示: 请在 IDE 中点击新会话，观察日志变化")
    
    # 主循环 - 定期记录心跳
    try:
        count = 0
        while True:
            time.sleep(5)
            count += 1
            if count % 12 == 0:  # 每分钟记录一次
                log(f"心跳 #{count//12} - 监听中...")
    except KeyboardInterrupt:
        log("监听器被用户中断")

if __name__ == "__main__":
    main()
