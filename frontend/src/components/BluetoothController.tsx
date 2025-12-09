'use client'

import { useState, useEffect, useRef } from 'react'

const SERVICE_UUID = '4fafc201-1fb5-459e-8fcc-c5c9c331914b'
const CHARACTERISTIC_UUID = 'beb5483e-36e1-4688-b7f5-ea07361b26a8'

interface BluetoothControllerProps {
  onConnectedChange: (connected: boolean, deviceName: string) => void
}

export default function BluetoothController({ onConnectedChange }: BluetoothControllerProps) {
  const [isConnected, setIsConnected] = useState(false)
  const [deviceName, setDeviceName] = useState('')
  const [isConnecting, setIsConnecting] = useState(false)
  const deviceRef = useRef<BluetoothDevice | null>(null)
  const characteristicRef = useRef<BluetoothRemoteGATTCharacteristic | null>(null)

  const handleConnect = async () => {
    if (isConnected) {
      handleDisconnect()
      return
    }

    setIsConnecting(true)
    try {
      const device = await navigator.bluetooth.requestDevice({
        filters: [{ name: 'Relisten-001' }],
        optionalServices: [SERVICE_UUID],
      })

      const server = await device.gatt?.connect()
      const service = await server?.getPrimaryService(SERVICE_UUID)
      const characteristic = await service?.getCharacteristic(CHARACTERISTIC_UUID)

      if (characteristic) {
        deviceRef.current = device
        characteristicRef.current = characteristic
        setDeviceName(device.name || 'Relisten-001')
        setIsConnected(true)
        onConnectedChange(true, device.name || 'Relisten-001')
        
        // 監聽斷開事件
        device.addEventListener('gattserverdisconnected', handleDisconnect)
      }
    } catch (error) {
      console.error('藍牙連接失敗:', error)
      setIsConnected(false)
      onConnectedChange(false, '')
    } finally {
      setIsConnecting(false)
    }
  }

  const handleDisconnect = () => {
    if (deviceRef.current?.gatt?.connected) {
      deviceRef.current.gatt.disconnect()
    }
    setIsConnected(false)
    setDeviceName('')
    deviceRef.current = null
    characteristicRef.current = null
    onConnectedChange(false, '')
  }

  // 導出發送命令函數供外部使用
  useEffect(() => {
    ;(window as any).sendBluetoothCommand = async (command: any) => {
      if (!characteristicRef.current) {
        console.error('未連接到設備')
        return false
      }

      try {
        const json = JSON.stringify(command)
        const encoder = new TextEncoder()
        const data = encoder.encode(json)
        await characteristicRef.current.writeValue(data)
        return true
      } catch (error) {
        console.error('發送命令失敗:', error)
        return false
      }
    }
  }, [])

  return (
    <div className="bg-gray-800 border border-gray-700 rounded-lg p-6 shadow-lg">
      <h2 className="text-xl font-bold mb-4 text-blue-400">藍牙連接</h2>
      
      <button
        onClick={handleConnect}
        disabled={isConnecting}
        className={`w-full py-3 px-4 rounded-lg font-semibold transition-all ${
          isConnected
            ? 'bg-red-600 hover:bg-red-700 text-white'
            : 'bg-blue-600 hover:bg-blue-700 text-white disabled:bg-gray-600'
        }`}
      >
        {isConnecting ? '連接中...' : isConnected ? '斷開連接' : '連接設備'}
      </button>

      {isConnected && (
        <div className="mt-4 p-3 bg-green-900/30 border border-green-700 rounded-lg">
          <p className="text-green-400 text-sm font-semibold">✓ 已連接</p>
          <p className="text-gray-300 text-sm mt-1">設備: {deviceName}</p>
        </div>
      )}

      <div className="mt-4 text-xs text-gray-400 space-y-1">
        <p>Service UUID:</p>
        <p className="font-mono bg-gray-900 p-2 rounded break-all">
          {SERVICE_UUID}
        </p>
        <p className="mt-3">Characteristic UUID:</p>
        <p className="font-mono bg-gray-900 p-2 rounded break-all">
          {CHARACTERISTIC_UUID}
        </p>
      </div>
    </div>
  )
}
