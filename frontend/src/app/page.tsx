'use client'

import { useState, useEffect } from 'react'
import BluetoothController from '@/components/BluetoothController'
import DeviceStatus from '@/components/DeviceStatus'
import CommandPanel from '@/components/CommandPanel'
import LogViewer from '@/components/LogViewer'

export default function Home() {
  const [isConnected, setIsConnected] = useState(false)
  const [deviceName, setDeviceName] = useState('')

  return (
    <main className="min-h-screen bg-gradient-to-br from-gray-900 via-gray-800 to-black">
      {/* 頂部導航 */}
      <header className="border-b border-gray-700 bg-gray-800/50 backdrop-blur">
        <div className="container mx-auto px-4 py-4">
          <h1 className="text-3xl font-bold bg-gradient-to-r from-blue-400 to-cyan-400 bg-clip-text text-transparent">
            Re:listen 感應器控制面板
          </h1>
          <p className="text-gray-400 mt-1">ESP-32 RFID/BLE/音效控制系統 v1.0.0</p>
        </div>
      </header>

      {/* 主內容 */}
      <div className="container mx-auto px-4 py-8">
        <div className="grid grid-cols-1 lg:grid-cols-3 gap-6">
          {/* 左側：連接和狀態 */}
          <div className="lg:col-span-1 space-y-6">
            <BluetoothController 
              onConnectedChange={(connected, name) => {
                setIsConnected(connected)
                setDeviceName(name)
              }}
            />
            <DeviceStatus isConnected={isConnected} deviceName={deviceName} />
          </div>

          {/* 右側：控制面板和日誌 */}
          <div className="lg:col-span-2 space-y-6">
            <CommandPanel isConnected={isConnected} />
            <LogViewer />
          </div>
        </div>
      </div>

      {/* 頁腳 */}
      <footer className="border-t border-gray-700 bg-gray-800/50 backdrop-blur mt-12">
        <div className="container mx-auto px-4 py-6 text-center text-gray-400">
          <p>Made with ❤️ for Re:listen Project</p>
          <p className="text-sm mt-2">Version 1.0.0 | 2025-12-09</p>
        </div>
      </footer>
    </main>
  )
}
