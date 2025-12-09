'use client'

import { useState, useEffect } from 'react'

interface LogEntry {
  timestamp: string
  type: 'info' | 'success' | 'warning' | 'error'
  message: string
}

export default function LogViewer() {
  const [logs, setLogs] = useState<LogEntry[]>([])

  useEffect(() => {
    const handleCommandSent = (e: any) => {
      const command = e.detail
      const timestamp = new Date().toLocaleTimeString('zh-Hant')
      setLogs(prev => [
        {
          timestamp,
          type: 'success',
          message: `發送命令: ${command.command}${
            command.audioId ? ` (ID: ${command.audioId})` : ''
          }${
            command.volume !== undefined ? ` (音量: ${command.volume})` : ''
          }`
        },
        ...prev.slice(0, 49)
      ])
    }

    window.addEventListener('commandSent', handleCommandSent)
    
    // 初始日誌
    const timestamp = new Date().toLocaleTimeString('zh-Hant')
    setLogs([
      {
        timestamp,
        type: 'info',
        message: '控制面板已啟動'
      }
    ])

    return () => window.removeEventListener('commandSent', handleCommandSent)
  }, [])

  const clearLogs = () => {
    setLogs([])
  }

  return (
    <div className="bg-gray-800 border border-gray-700 rounded-lg p-6 shadow-lg">
      <div className="flex items-center justify-between mb-4">
        <h2 className="text-xl font-bold text-blue-400">通訊日誌</h2>
        <button
          onClick={clearLogs}
          className="text-xs px-3 py-1 bg-gray-700 hover:bg-gray-600 rounded transition-all"
        >
          清除
        </button>
      </div>

      <div className="bg-gray-900 rounded-lg border border-gray-700 max-h-96 overflow-y-auto font-mono text-xs space-y-1 p-3">
        {logs.length === 0 ? (
          <div className="text-gray-500 text-center py-8">
            暫無日誌
          </div>
        ) : (
          logs.map((log, idx) => (
            <div
              key={idx}
              className={`flex gap-2 ${
                log.type === 'success'
                  ? 'text-green-400'
                  : log.type === 'error'
                  ? 'text-red-400'
                  : log.type === 'warning'
                  ? 'text-yellow-400'
                  : 'text-gray-400'
              }`}
            >
              <span className="text-gray-600 flex-shrink-0">
                [{log.timestamp}]
              </span>
              <span className="text-gray-500 flex-shrink-0">
                {log.type === 'success' ? '✓' : log.type === 'error' ? '✗' : '•'}
              </span>
              <span>{log.message}</span>
            </div>
          ))
        )}
      </div>

      <div className="mt-4 text-xs text-gray-500 space-y-1">
        <p>• 最多顯示 50 條日誌</p>
        <p>• 新的日誌會顯示在頂部</p>
      </div>
    </div>
  )
}
