'use client'

interface DeviceStatusProps {
  isConnected: boolean
  deviceName: string
}

export default function DeviceStatus({ isConnected, deviceName }: DeviceStatusProps) {
  return (
    <div className="bg-gray-800 border border-gray-700 rounded-lg p-6 shadow-lg">
      <h2 className="text-xl font-bold mb-4 text-blue-400">裝置狀態</h2>
      
      <div className="space-y-3">
        <div className="flex items-center justify-between">
          <span className="text-gray-300">連接狀態:</span>
          <span className={`font-semibold ${isConnected ? 'text-green-400' : 'text-red-400'}`}>
            {isConnected ? '✓ 已連接' : '✗ 未連接'}
          </span>
        </div>

        <div className="flex items-center justify-between">
          <span className="text-gray-300">裝置名稱:</span>
          <span className="font-mono text-sm text-gray-300">
            {deviceName || '無'}
          </span>
        </div>

        <div className="h-1 bg-gray-700 rounded-full overflow-hidden">
          <div
            className={`h-full transition-all ${
              isConnected ? 'w-full bg-green-500' : 'w-0 bg-red-500'
            }`}
          />
        </div>
      </div>

      {isConnected && (
        <div className="mt-4 p-3 bg-blue-900/30 border border-blue-700 rounded-lg">
          <p className="text-blue-300 text-sm font-semibold">系統就緒</p>
          <p className="text-gray-400 text-xs mt-1">
            您現在可以發送指令到 ESP-32 感應器模組
          </p>
        </div>
      )}
    </div>
  )
}
