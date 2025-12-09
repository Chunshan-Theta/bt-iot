'use client'

import { useState } from 'react'

interface CommandPanelProps {
  isConnected: boolean
}

export default function CommandPanel({ isConnected }: CommandPanelProps) {
  const [audioId, setAudioId] = useState(1)
  const [volume, setVolume] = useState(20)
  const [correctUID, setCorrectUID] = useState('53:17:CA:13:13:00:01')
  const [isSending, setIsSending] = useState(false)
  const [lastCommand, setLastCommand] = useState('')

  const sendCommand = async (command: any) => {
    if (!isConnected) {
      alert('請先連接到設備')
      return
    }

    setIsSending(true)
    try {
      const result = await (window as any).sendBluetoothCommand(command)
      if (result) {
        setLastCommand(JSON.stringify(command, null, 2))
        // 添加到日誌
        const event = new CustomEvent('commandSent', { detail: command })
        window.dispatchEvent(event)
      }
    } catch (error) {
      console.error('發送失敗:', error)
    } finally {
      setIsSending(false)
    }
  }

  return (
    <div className="bg-gray-800 border border-gray-700 rounded-lg p-6 shadow-lg">
      <h2 className="text-xl font-bold mb-4 text-blue-400">控制面板</h2>

      {/* PLAY_QUIZ */}
      <div className="mb-6 p-4 bg-gray-900 rounded-lg border border-gray-700">
        <h3 className="text-green-400 font-semibold mb-3 flex items-center gap-2">
          <span className="bg-green-900 rounded-full w-6 h-6 flex items-center justify-center text-xs">▶</span>
          播放題目 (PLAY_QUIZ)
        </h3>
        <div className="space-y-3">
          <div>
            <label className="block text-sm text-gray-400 mb-1">
              音效 ID: {audioId}
            </label>
            <input
              type="range"
              min="1"
              max="9999"
              value={audioId}
              onChange={(e) => setAudioId(Number(e.target.value))}
              className="w-full"
              disabled={!isConnected}
            />
          </div>

          <div>
            <label className="block text-sm text-gray-400 mb-1">
              正確答案 UID
            </label>
            <input
              type="text"
              value={correctUID}
              onChange={(e) => setCorrectUID(e.target.value)}
              placeholder="53:17:CA:13:13:00:01"
              className="w-full px-3 py-2 bg-gray-800 border border-gray-600 rounded text-gray-100 text-sm focus:outline-none focus:border-blue-500"
              disabled={!isConnected}
            />
          </div>

          <button
            onClick={() => sendCommand({
              command: 'PLAY_QUIZ',
              audioId,
              correctUID
            })}
            disabled={!isConnected || isSending}
            className="w-full py-2 bg-green-600 hover:bg-green-700 disabled:bg-gray-600 rounded font-semibold text-sm transition-all"
          >
            {isSending ? '發送中...' : '播放題目'}
          </button>
        </div>
      </div>

      {/* PLAY_SOUND */}
      <div className="mb-6 p-4 bg-gray-900 rounded-lg border border-gray-700">
        <h3 className="text-blue-400 font-semibold mb-3 flex items-center gap-2">
          <span className="bg-blue-900 rounded-full w-6 h-6 flex items-center justify-center text-xs">♪</span>
          播放聲音 (PLAY_SOUND)
        </h3>
        <button
          onClick={() => sendCommand({
            command: 'PLAY_SOUND',
            audioId: audioId
          })}
          disabled={!isConnected || isSending}
          className="w-full py-2 bg-blue-600 hover:bg-blue-700 disabled:bg-gray-600 rounded font-semibold text-sm transition-all"
        >
          {isSending ? '發送中...' : '播放聲音'}
        </button>
      </div>

      {/* SET_VOLUME */}
      <div className="mb-6 p-4 bg-gray-900 rounded-lg border border-gray-700">
        <h3 className="text-yellow-400 font-semibold mb-3 flex items-center gap-2">
          <span className="bg-yellow-900 rounded-full w-6 h-6 flex items-center justify-center text-xs">🔊</span>
          音量控制 (SET_VOLUME)
        </h3>
        <div className="space-y-3">
          <div>
            <div className="flex justify-between mb-1">
              <label className="text-sm text-gray-400">音量</label>
              <span className="text-sm font-semibold text-yellow-400">{volume} / 30</span>
            </div>
            <input
              type="range"
              min="0"
              max="30"
              value={volume}
              onChange={(e) => setVolume(Number(e.target.value))}
              className="w-full"
              disabled={!isConnected}
            />
          </div>

          <button
            onClick={() => sendCommand({
              command: 'SET_VOLUME',
              volume: volume
            })}
            disabled={!isConnected || isSending}
            className="w-full py-2 bg-yellow-600 hover:bg-yellow-700 disabled:bg-gray-600 rounded font-semibold text-sm transition-all"
          >
            {isSending ? '發送中...' : '設置音量'}
          </button>
        </div>
      </div>

      {/* STOP_AUDIO */}
      <div className="mb-6 p-4 bg-gray-900 rounded-lg border border-gray-700">
        <h3 className="text-red-400 font-semibold mb-3 flex items-center gap-2">
          <span className="bg-red-900 rounded-full w-6 h-6 flex items-center justify-center text-xs">⏹</span>
          停止播放 (STOP_AUDIO)
        </h3>
        <button
          onClick={() => sendCommand({ command: 'STOP_AUDIO' })}
          disabled={!isConnected || isSending}
          className="w-full py-2 bg-red-600 hover:bg-red-700 disabled:bg-gray-600 rounded font-semibold text-sm transition-all"
        >
          {isSending ? '發送中...' : '停止播放'}
        </button>
      </div>

      {/* LED_CONTROL */}
      <div className="mb-6 p-4 bg-gray-900 rounded-lg border border-gray-700">
        <h3 className="text-cyan-400 font-semibold mb-3 flex items-center gap-2">
          <span className="bg-cyan-900 rounded-full w-6 h-6 flex items-center justify-center text-xs">💡</span>
          LED 控制 (LED_CONTROL)
        </h3>
        <div className="grid grid-cols-2 gap-2">
          <button
            onClick={() => sendCommand({
              command: 'LED_CONTROL',
              action: 'ON',
              duration: 3000
            })}
            disabled={!isConnected || isSending}
            className="py-2 bg-cyan-600 hover:bg-cyan-700 disabled:bg-gray-600 rounded font-semibold text-sm transition-all"
          >
            開啟 LED
          </button>
          <button
            onClick={() => sendCommand({
              command: 'LED_CONTROL',
              action: 'OFF',
              duration: 0
            })}
            disabled={!isConnected || isSending}
            className="py-2 bg-gray-700 hover:bg-gray-600 disabled:bg-gray-600 rounded font-semibold text-sm transition-all"
          >
            關閉 LED
          </button>
        </div>
      </div>

      {lastCommand && (
        <div className="p-3 bg-gray-900 rounded-lg border border-gray-700">
          <p className="text-xs text-gray-400 mb-1">最後發送的指令:</p>
          <pre className="text-xs text-gray-300 overflow-auto max-h-24 font-mono">
            {lastCommand}
          </pre>
        </div>
      )}
    </div>
  )
}
