#!/usr/bin/env python3
"""
VexKit MCP Bridge - stdio to TCP 桥接
Agent 通过 stdio 与本程序通信，本程序转发到 UE Editor 的 TCP Server

改进版：使用阻塞socket + select，更健壮的响应处理
"""

import sys
import socket
import json
import time
import argparse
import select
import threading
import os
from pathlib import Path

class VexKitMCPBridge:
    def __init__(self, host: str = '127.0.0.1', port: int = 8766):
        self.host = host
        self.port = port
        self.socket: socket.socket | None = None
        self.connected = False
        self.recv_buffer = ""
        self._lock = threading.Lock()

    def _find_port_file(self) -> Path | None:
        script_path = Path(__file__).resolve()
        for parent in script_path.parents:
            if any(parent.glob("*.uproject")):
                return parent / "Saved" / "VexKitMCP" / "port.txt"
        return None

    def _resolve_port(self) -> int:
        env_port = os.getenv("VEXKIT_MCP_PORT")
        if env_port:
            try:
                return int(env_port)
            except ValueError:
                pass

        port_file = self._find_port_file()
        if port_file and port_file.exists():
            try:
                text = port_file.read_text(encoding="utf-8").strip()
                if text:
                    return int(text)
            except Exception:
                pass
        return self.port
        
    def connect(self) -> bool:
        """连接到 UE Editor TCP Server"""
        max_retries = 5

        self.port = self._resolve_port()
        
        for retry in range(max_retries):
            try:
                self.socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
                self.socket.settimeout(5)  # 连接超时5秒
                self.socket.connect((self.host, self.port))
                self.socket.settimeout(None)  # 连接后取消超时，使用select控制
                self.connected = True
                self._log(f"Connected to UE Editor at {self.host}:{self.port}")
                return True
            except ConnectionRefusedError:
                self._log(f"Connection refused, retrying ({retry+1}/{max_retries})...")
                time.sleep(1)
            except socket.timeout:
                self._log(f"Connection timeout, retrying ({retry+1}/{max_retries})...")
                time.sleep(1)
            except Exception as e:
                self._log(f"Connection error: {e}, retrying ({retry+1}/{max_retries})...")
                time.sleep(1)
            finally:
                if not self.connected and self.socket:
                    try:
                        self.socket.close()
                    except:
                        pass
                    self.socket = None
        
        return False
    
    def disconnect(self):
        """断开连接"""
        if self.socket:
            try:
                self.socket.shutdown(socket.SHUT_RDWR)
            except:
                pass
            try:
                self.socket.close()
            except:
                pass
            self.socket = None
        self.connected = False
    
    def _log(self, message: str):
        """输出日志到 stderr"""
        print(f"[VexKit Bridge] {message}", file=sys.stderr, flush=True)
    
    def _send_to_ue(self, data: str) -> bool:
        """发送数据到 UE，返回是否成功"""
        if not self.socket or not self.connected:
            return False
        
        try:
            msg = (data + '\n').encode('utf-8')
            total_sent = 0
            while total_sent < len(msg):
                sent = self.socket.send(msg[total_sent:])
                if sent == 0:
                    self._log("Socket connection broken during send")
                    self.connected = False
                    return False
                total_sent += sent
            return True
        except Exception as e:
            self._log(f"Send error: {e}")
            self.connected = False
            return False
    
    def _receive_line(self, timeout: float = 30.0) -> str | None:
        """从UE接收一行数据，带超时"""
        if not self.socket or not self.connected:
            return None
        
        start_time = time.time()
        
        while time.time() - start_time < timeout:
            # 检查buffer中是否已有完整行
            if '\n' in self.recv_buffer:
                line, self.recv_buffer = self.recv_buffer.split('\n', 1)
                line = line.strip()
                if not line:
                    continue
                return line
            
            # 使用select等待数据，最多等1秒
            remaining = timeout - (time.time() - start_time)
            wait_time = min(1.0, max(0.1, remaining))
            
            try:
                readable, _, errored = select.select([self.socket], [], [self.socket], wait_time)
                
                if errored:
                    self._log("Socket error detected")
                    self.connected = False
                    return None
                
                if readable:
                    try:
                        data = self.socket.recv(65536)
                        if not data:
                            self._log("Socket closed by remote")
                            self.connected = False
                            return None
                        
                        decoded = data.decode('utf-8')
                        self.recv_buffer += decoded
                        self._log(f"Received {len(data)} bytes from UE")
                        
                    except Exception as e:
                        self._log(f"Receive error: {e}")
                        self.connected = False
                        return None
                        
            except Exception as e:
                self._log(f"Select error: {e}")
                self.connected = False
                return None
        
        self._log(f"Receive timeout after {timeout}s")
        return None
    
    def send_and_receive(self, request: dict, timeout: float = 30.0) -> dict:
        """发送请求并等待响应"""
        request_id = request.get('id')
        method = request.get('method', 'unknown')
        
        # 发送
        if not self._send_to_ue(json.dumps(request)):
            return {
                "jsonrpc": "2.0",
                "id": request_id,
                "error": {"code": -32000, "message": "Failed to send request"}
            }
        
        self._log(f"Sent request: {method}")
        
        # notifications不需要响应
        if request_id is None:
            return {}
        
        # 等待响应
        response_line = self._receive_line(timeout)
        
        if response_line is None:
            return {
                "jsonrpc": "2.0",
                "id": request_id,
                "error": {"code": -32000, "message": "Request timeout"}
            }
        
        try:
            response = json.loads(response_line)
            self._log(f"Got response for {method}")
            return response
        except json.JSONDecodeError as e:
            self._log(f"Invalid JSON response: {e} line={response_line!r}")
            return {
                "jsonrpc": "2.0",
                "id": request_id,
                "error": {"code": -32000, "message": f"Invalid JSON response: {e}"}
            }
    
    def run(self):
        """主循环 - 处理 stdio"""
        if not self.connect():
            self._log("Failed to connect to UE Editor. Make sure UE Editor is running.")
            error_response = {
                "jsonrpc": "2.0",
                "id": 0,
                "error": {"code": -32000, "message": "Failed to connect to UE Editor"}
            }
            print(json.dumps(error_response), flush=True)
            return
        
        try:
            while self.connected:
                # 使用select同时监听stdin和socket
                # 在Windows上stdin不能用select，所以用阻塞读
                try:
                    line = sys.stdin.readline()
                except KeyboardInterrupt:
                    break
                
                if not line:
                    # stdin关闭
                    self._log("stdin closed, exiting")
                    break
                
                line = line.strip()
                if not line:
                    continue
                
                # 解析请求
                try:
                    request = json.loads(line)
                except json.JSONDecodeError:
                    self._log(f"Invalid JSON input: {line[:100]}")
                    continue
                
                # 发送并等待响应
                response = self.send_and_receive(request)
                
                # 输出响应
                if response:
                    print(json.dumps(response), flush=True)
                    
        except Exception as e:
            self._log(f"Unexpected error: {e}")
        finally:
            self.disconnect()


def main():
    parser = argparse.ArgumentParser(description='VexKit MCP Bridge')
    parser.add_argument('--host', default='127.0.0.1', help='UE Editor host')
    parser.add_argument('--port', type=int, default=8765, help='UE Editor port')
    args = parser.parse_args()
    
    bridge = VexKitMCPBridge(host=args.host, port=args.port)
    bridge.run()


if __name__ == '__main__':
    main()
