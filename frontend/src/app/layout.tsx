import type { Metadata } from 'next'
import './globals.css'

export const metadata: Metadata = {
  title: 'Re:listen 感應器控制面板',
  description: 'ESP-32 RFID/BLE/音效控制系統',
}

export default function RootLayout({
  children,
}: {
  children: React.ReactNode
}) {
  return (
    <html lang="zh-Hant">
      <body className="bg-gray-900 text-gray-100">{children}</body>
    </html>
  )
}
