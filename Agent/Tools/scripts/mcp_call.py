#!/usr/bin/env python3
"""
通用MCP调用脚本 - 结果写入文件避免stdout截断
用法: python mcp_call.py <tool_name> [json_args]
结果写入: mcp_outputs/<timestamp>_<tool>.json

增强功能：
- 调用前检测UE健康状态
- 区分连接超时、UE挂起、UE崩溃等情况
"""

import subprocess
import json
import sys
import os
import time
from datetime import datetime

PLUGIN_ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
BRIDGE = os.path.join(PLUGIN_ROOT, 'Source', 'VexKitMCP', 'Bridge', 'vexkit_mcp_bridge.py')
OUTPUT_DIR = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'mcp_outputs')
HEALTH_SCRIPT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'ue_health.py')

def get_output_file(tool_name: str) -> str:
    """生成唯一的输出文件名"""
    os.makedirs(OUTPUT_DIR, exist_ok=True)
    timestamp = datetime.now().strftime('%Y%m%d_%H%M%S_%f')[:-3]
    safe_name = tool_name.replace('vexkit_', '').replace('/', '_')[:30]
    return os.path.join(OUTPUT_DIR, f'{timestamp}_{safe_name}.json')

def check_ue_health() -> dict:
    """检查UE健康状态"""
    try:
        result = subprocess.run(
            ['python', HEALTH_SCRIPT],
            capture_output=True, text=True, timeout=15
        )
        if result.stdout.strip():
            return json.loads(result.stdout.strip())
    except Exception as e:
        return {'diagnosis': 'check_failed', 'error': str(e)}
    return {'diagnosis': 'unknown'}

def wait_for_ue_responding(max_wait: float = 20.0, interval: float = 2.0) -> dict:
    """等待UE从短暂无响应恢复"""
    deadline = time.time() + max_wait
    last = {'diagnosis': 'unknown'}
    while time.time() < deadline:
        last = check_ue_health()
        diag = last.get('diagnosis', 'unknown')
        if diag == 'healthy':
            return last
        if diag in ('fatal_dialog', 'crashed_recently', 'not_running'):
            return last
        time.sleep(interval)
    return last

def call_mcp(tool_name: str, args: dict = None, timeout: float = 60) -> dict:
    """调用MCP工具并返回结果"""
    # 先检查UE健康状态
    health = check_ue_health()
    diagnosis = health.get('diagnosis', 'unknown')
    
    if diagnosis == 'not_running':
        return {
            'error': 'ue_not_running',
            'message': 'UE Editor is not running. Please start UE first.',
            'health': health
        }
    elif diagnosis == 'fatal_dialog':
        return {
            'error': 'ue_fatal_dialog',
            'message': f'UE Editor has a fatal error dialog: {health.get("fatal_window", "unknown")}',
            'health': health
        }
    elif diagnosis == 'not_responding':
        # 短暂无响应时等待恢复，避免误判
        recovered = wait_for_ue_responding()
        diagnosis = recovered.get('diagnosis', 'unknown')
        if diagnosis != 'healthy':
            return {
                'error': 'ue_not_responding',
                'message': 'UE Editor is not responding (hung/frozen).',
                'health': recovered
            }
        health = recovered
    elif diagnosis == 'crashed_recently':
        crash_info = health.get('latest_crash', {})
        return {
            'error': 'ue_crashed',
            'message': f'UE Editor crashed recently: {crash_info.get("error", "")[:200]}',
            'health': health
        }
    
    # UE健康，继续调用MCP
    request = {
        'jsonrpc': '2.0',
        'id': 1,
        'method': 'tools/call',
        'params': {
            'name': tool_name,
            'arguments': args or {}
        }
    }
    
    proc = subprocess.Popen(
        ['python', BRIDGE],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True
    )
    
    try:
        stdout, stderr = proc.communicate(input=json.dumps(request) + '\n', timeout=timeout)
    except subprocess.TimeoutExpired:
        proc.kill()
        # 超时后再次检查UE状态
        health_after = check_ue_health()
        diag_after = health_after.get('diagnosis', 'unknown')
        
        if diag_after in ('fatal_dialog', 'not_responding'):
            return {
                'error': 'ue_hung_during_call',
                'message': f'UE Editor became unresponsive during MCP call. Status: {diag_after}',
                'health': health_after,
                'timeout': timeout
            }
        elif diag_after in ('not_running', 'crashed_recently'):
            return {
                'error': 'ue_crashed_during_call',
                'message': 'UE Editor crashed during MCP call.',
                'health': health_after,
                'timeout': timeout
            }
        else:
            return {
                'error': 'mcp_timeout',
                'message': f'MCP call timed out after {timeout}s, but UE appears healthy.',
                'health': health_after,
                'timeout': timeout
            }
    
    result = {
        'tool': tool_name,
        'args': args,
        'raw_stdout': stdout,
        'stderr': stderr,
        'exitCode': proc.returncode,
        'ue_health': diagnosis
    }
    
    # 解析响应
    try:
        if stdout.strip():
            response = json.loads(stdout.strip())
            result['response'] = response
            
            if 'result' in response:
                content = response['result'].get('content', [])
                if content and len(content) > 0:
                    text = content[0].get('text', '{}')
                    try:
                        result['data'] = json.loads(text)
                    except:
                        result['data'] = text
            elif 'error' in response:
                result['error'] = response['error']
    except json.JSONDecodeError as e:
        result['parse_error'] = str(e)
    
    return result


def main():
    if len(sys.argv) < 2:
        print('Usage: python mcp_call.py <tool_name> [json_args]')
        print('Result will be written to mcp_outputs/<timestamp>_<tool>.json')
        print('\nOptions:')
        print('  --skip-health    Skip UE health check')
        print('  --timeout=N      Set timeout in seconds (default: 60)')
        sys.exit(1)
    
    tool_name = sys.argv[1]
    args = {}
    skip_health = False
    timeout = 60
    
    for arg in sys.argv[2:]:
        if arg == '--skip-health':
            skip_health = True
        elif arg.startswith('--timeout='):
            try:
                timeout = float(arg.split('=')[1])
            except:
                pass
        elif arg.startswith('@'):
            try:
                with open(arg[1:], 'r', encoding='utf-8') as f:
                    args = json.load(f)
            except Exception as e:
                print(f'Failed to read args file: {e}')
                sys.exit(1)
        else:
            try:
                args = json.loads(arg)
            except json.JSONDecodeError as e:
                print(f'Invalid JSON args: {e}')
                sys.exit(1)
    
    # 健康检查（可跳过）
    if not skip_health:
        print('Checking UE health...')
        health = check_ue_health()
        diagnosis = health.get('diagnosis', 'unknown')
        print(f'UE Status: {diagnosis}')
        
        if diagnosis != 'healthy':
            output_file = get_output_file(tool_name)
            error_result = {
                'tool': tool_name,
                'error': f'ue_{diagnosis}',
                'message': f'UE is not healthy: {diagnosis}',
                'health': health
            }
            with open(output_file, 'w', encoding='utf-8') as f:
                json.dump(error_result, f, indent=2, ensure_ascii=False)
            print(f'Error: UE is not healthy ({diagnosis})')
            print(f'\nOutput: {output_file}')
            sys.exit(1)
    
    print(f'Calling {tool_name}...')
    result = call_mcp(tool_name, args, timeout)
    
    output_file = get_output_file(tool_name)
    with open(output_file, 'w', encoding='utf-8') as f:
        json.dump(result, f, indent=2, ensure_ascii=False)
    
    # 输出摘要
    if 'error' in result:
        err = result['error']
        if isinstance(err, dict):
            print(f'Error: {err.get("message", err)}')
        else:
            print(f'Error: {err}')
            if 'message' in result:
                print(f'  {result["message"]}')
    elif 'data' in result:
        data = result['data']
        if isinstance(data, dict):
            print(f'Success: {len(json.dumps(data))} bytes')
            for key in list(data.keys())[:3]:
                val = data[key]
                if isinstance(val, list):
                    print(f'  {key}: [{len(val)} items]')
                elif isinstance(val, dict):
                    print(f'  {key}: {{{len(val)} keys}}')
                else:
                    print(f'  {key}: {str(val)[:50]}')
        else:
            print(f'Success: {str(data)[:100]}')
    else:
        print('Done')
    
    print(f'\nOutput: {output_file}')


if __name__ == '__main__':
    main()
