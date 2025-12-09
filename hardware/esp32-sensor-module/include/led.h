#ifndef LED_HANDLER_H
#define LED_HANDLER_H

/**
 * LED 控制模組
 * 負責 WS2812B LED 燈條的控制
 */

#include <Arduino.h>
#include "state.h"

// LED 接腳定義
#define LED_PIN 25  // GPIO 25

/**
 * LED 燈條類別
 * 簡化版：只進行開關控制（未使用 WS2812B 完整功能）
 * 未來可使用 FastLED 或 Adafruit_NeoPixel 庫進行彩色控制
 */
class LEDHandler {
private:
  bool initialized;
  
public:
  LEDHandler() : initialized(false) {}
  
  /**
   * 初始化 LED
   */
  bool initialize() {
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);  // 預設關閉
    initialized = true;
    Serial.println("[LED] Initialized successfully");
    return true;
  }
  
  /**
   * 開啟 LED
   */
  void on() {
    if (!initialized) return;
    digitalWrite(LED_PIN, HIGH);
    Serial.println("[LED] Turned on");
  }
  
  /**
   * 關閉 LED
   */
  void off() {
    if (!initialized) return;
    digitalWrite(LED_PIN, LOW);
    Serial.println("[LED] Turned off");
  }
  
  /**
   * 閃爍 LED（指定次數）
   */
  void blink(int count = 3, int delayMs = 200) {
    if (!initialized) return;
    
    for (int i = 0; i < count; i++) {
      on();
      delay(delayMs);
      off();
      delay(delayMs);
    }
  }
  
  /**
   * 控制 LED 並自動關閉
   * @param duration 持續時間（毫秒），0 表示持續開啟
   */
  void control(bool on, int duration = 0) {
    if (!initialized) return;
    
    if (on) {
      on();
      StateManager::setLED(true, duration);
    } else {
      off();
      StateManager::setLED(false, 0);
    }
  }
  
  /**
   * 更新 LED 狀態（應該在主迴圈中定期呼叫）
   */
  void update() {
    if (!initialized) return;
    
    if (StateManager::shouldLEDTurnOff()) {
      off();
      StateManager::setLED(false, 0);
    }
  }
  
  /**
   * 檢查初始化狀態
   */
  bool isInitialized() const {
    return initialized;
  }
};

#endif
